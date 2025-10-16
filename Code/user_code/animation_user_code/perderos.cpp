#include "perderos.h"
#include "systems/event_system.h"
#include "EventSystem.h"
#include "DevelopmentTools.h"

namespace user_code::animation {
	perderos::perderos()
#ifndef RELEASE
		:	debugger_{ gEnv->pGameFramework->GetIPersistantDebug() }
#endif // !RELEASE
	{}
	
	void perderos::subscribe_to_game_events()
	{
		const auto id = (*entity_)->GetId();
		BoomerShooterEventSystem::instance().subscribe<DamageReactionEvent>(id, [this](const EventBase&)
		{
			if (not stunned_action_ or not (stunned_action_->GetStatus() == IAction::Installed))
				is_stunned_ = true;
		});

		BoomerShooterEventSystem::instance().subscribe<MelleeAttackEvent>(id, [this](const EventBase& event)
		{
			target_entity_ = std::addressof(static_cast<const MelleeAttackEvent&>(event).target_.get());
			is_attacking_ = true;
		});

		BoomerShooterEventSystem::instance().subscribe<DeadEvent>(id, [=](const EventBase&)
		{
			if (not is_dead_) {
				is_dead_ = true;
				DevelopmentTools::play_3d_sound("perderos_death", (*entity_)->GetWorldPos(), id);
			}
		});
	}

	void perderos::unsubscribe_to_game_events()
	{
		const auto entity_id = (*entity_)->GetId();
		BoomerShooterEventSystem::instance().unsubscribe<DamageReactionEvent>(entity_id);
		BoomerShooterEventSystem::instance().unsubscribe<MelleeAttackEvent>(entity_id);
		BoomerShooterEventSystem::instance().unsubscribe<DeadEvent>(entity_id);
	}

	void perderos::initialize(
			IEntity** entity
		,	const SControllerDef** controller_definition
		,	IActionController** action_controller
	)
	{
		entity_ = entity;
		controller_definition_ = controller_definition;
		action_controller_ = action_controller;

		idle_fragmend_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "idle");
		walk_fragmend_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "walk");
		melee_fragment_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "melee");
		left_melee_fragment_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "melee_left");
		right_melee_fragment_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "melee_right");
		hit_reaction_fwd_fragment_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "hit_reaction_fwd");

		idle_action_ = DevelopmentTools::make_animation_action(0, idle_fragmend_id_, IAction::Interruptable);
		(*action_controller_)->Queue(*idle_action_);
	}

	void perderos::process_event(const SEntityEvent& event)
	{
		using namespace DevelopmentTools;

		if (is_dead_)
			return;

		const auto parent = get_parent(*(*entity_));

		switch (event.event) {
		case Cry::Entity::EEvent::Update:
		{
			if (get_physics_status<pe_status_living>(*parent).vel.len2() >= 5.5f) {
				if (is_idle_) {
					is_idle_ = false;

					walk_action_ = make_animation_action(10, walk_fragmend_id_, IAction::Interruptable);
					(*action_controller_)->Queue(*walk_action_);
				}
			}
			else {
				if (walk_action_)
					walk_action_->Stop();

				is_idle_ = true;
			}

			if (is_attacking_) {
				is_attacking_ = false;

				const auto forward_vector = (*entity_)->GetForwardDir();
				const auto direction_to_player = (target_entity_->GetWorldPos() - (*entity_)->GetWorldPos());
				const auto target_angle = forward_vector.x * direction_to_player.y - forward_vector.y * direction_to_player.x;
				if (target_angle > 1.25f) {
					attacking_action_ = make_animation_action(20, left_melee_fragment_id_);
					tls::systems::boomer_shooter_event_system_t::instance().send<attack_event>(
							parent->GetId()
						,	attack_state::attack_to_side
					);
				}
				else if (target_angle < -1.25f) {
					attacking_action_ = make_animation_action(20, right_melee_fragment_id_);
					tls::systems::boomer_shooter_event_system_t::instance().send<attack_event>(
							parent->GetId()
						,	attack_state::attack_to_side
					);
				}
				else {
					attacking_action_ = make_animation_action(20, melee_fragment_id_);
					tls::systems::boomer_shooter_event_system_t::instance().send<attack_event>(
							parent->GetId()
						,	attack_state::attack_to_front
					);
				}

				(*action_controller_)->Queue(*attacking_action_);
			}

			if (is_stunned_) {
				is_stunned_ = false;

				stunned_action_ = make_animation_action(30, hit_reaction_fwd_fragment_id_);
				(*action_controller_)->Queue(*stunned_action_);
			}
		}
		break;

		case Cry::Entity::EEvent::AnimationEvent:
		{
			const auto animation_event = make_ptr(reinterpret_cast<const AnimEventInstance*>(event.nParam[0]));
			const auto character = make_ptr(reinterpret_cast<const ICharacterInstance*>(event.nParam[1]));
			if (stricmp(animation_event->m_EventName, "melee") == 0) {
				const auto bone_id = character->GetIDefaultSkeleton().GetJointIDByName(animation_event->m_BonePathName);
				const auto bone_transform = character->GetISkeletonPose()->GetAbsJointByID(bone_id);
				const auto melee_location = (*entity_)->GetWorldTM() * bone_transform.t;
				const auto min_box = melee_location + (make_unit_vector3() * -1.0f);
				const auto max_box = melee_location + make_unit_vector3();
				const auto entities_in_box = get_entities_in_box(min_box, max_box, ent_living);
				for (const auto physical_entity : entities_in_box) {
					const auto entity = search_entity_by_physics(physical_entity);
					auto& event_system = BoomerShooterEventSystem::instance();
					if (const auto child = get_child(*entity)) {
						if ((*entity_)->GetId() == child->GetId())
							continue;

						event_system.send(child->GetId(), ExplosiveDamageEvent{ melee_location, ZERO, *child, *(*entity_), 55 });

						const auto impulse_direction = (*entity_)->GetForwardDir();
						impulse_entity_by_physics(*entity, melee_location, impulse_direction * 850.0f);
					}

					tls::utils::shake_params shaking{ 8.55f, 14.55f, 0.09185f, 0.145f, 0.335f };
					event_system.send(entity->GetId(), ShakeEvent{ shaking });
				}

				tls::systems::boomer_shooter_event_system_t::instance().send<attack_event>(
						parent->GetId()
					,	attack_state::attack_end
				);

#ifndef RELEASE
				if (const auto console_variable = gEnv->pConsole->GetCVar("dv_DebugTrigger")) {
					if (console_variable->GetIVal()) {
						debugger_->Begin("melee", false);
						debugger_->AddAABB(min_box, max_box, Col_Red, 5.0f);
					}
				}
#endif // !RELEASE
			}
		}
		break;
		}
	}
}	// namespace user_code::animation