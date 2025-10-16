#include "satyr.h"
#include "systems/event_system.h"
#include "EventSystem.h"
#include "DevelopmentTools.h"

#include <CryAISystem/Components/IEntityNavigationComponent.h>

namespace user_code::animation {
	satyr::satyr()
#ifndef RELEASE
		:	debugger_{ gEnv->pGameFramework->GetIPersistantDebug() }
#endif // !RELEASE
	{}
	
	void satyr::subscribe_to_game_events()
	{
		/*const auto id = (*entity_)->GetId();
		BoomerShooterEventSystem::instance().subscribe<DamageReactionEvent>(id, [=](const EventBase&)
		{
			if (not stunned_action_ or not (stunned_action_->GetStatus() == IAction::Installed)) {
				is_stunned_ = true;
				is_still_stunned_ = true;
				apply_root_motion_ = true;

				const auto parent = DevelopmentTools::get_parent(*(*entity_));
				BoomerShooterEventSystem::instance().send(parent->GetId(), ApplyRootMotionEvent{});

				TimerManager::instance().make_timer(hit_reaction_timer_id_, 3.31f, false, [=]
				{
					is_still_stunned_ = false;
					apply_root_motion_ = false;
					BoomerShooterEventSystem::instance().send(parent->GetId(), DontApplyRootMotionEvent{});
				});
			}
		});

		BoomerShooterEventSystem::instance().subscribe<MelleeAttackEvent>(id, [=](const EventBase&)
		{
			if (not is_stunned_) {
				is_attacking_ = true;
				apply_root_motion_ = true;

				const auto parent = DevelopmentTools::get_parent(*(*entity_));
				BoomerShooterEventSystem::instance().send(parent->GetId(), ApplyRootMotionEvent{});

				TimerManager::instance().make_timer(attacking_timer_id_, 2.15f, false, [=]
				{
					apply_root_motion_ = false;
					BoomerShooterEventSystem::instance().send(parent->GetId(), DontApplyRootMotionEvent{});
				});
			}
		});

		BoomerShooterEventSystem::instance().subscribe<DeadEvent>(id, [=](const EventBase&)
		{
			if (not is_dead_) {
				is_dead_ = true;

				DevelopmentTools::play_3d_sound("zombie_death", (*entity_)->GetWorldPos(), id);

				TimerManager::instance().remove_timer(attacking_timer_id_);
				TimerManager::instance().remove_timer(hit_reaction_timer_id_);
			}
		});*/
	}

	void satyr::unsubscribe_to_game_events()
	{
		//const auto entity_id = (*entity_)->GetId();
		//BoomerShooterEventSystem::instance().unsubscribe<DamageReactionEvent>(entity_id);
		//BoomerShooterEventSystem::instance().unsubscribe<MelleeAttackEvent>(entity_id);
		//BoomerShooterEventSystem::instance().unsubscribe<DeadEvent>(entity_id);
	}

	void satyr::initialize(
			IEntity** entity
		,	const SControllerDef** controller_definition
		,	IActionController** action_controller
	)
	{
		/*entity_ = entity;
		controller_definition_ = controller_definition;
		action_controller_ = action_controller;

		idle_fragmend_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "idle");
		walk_fragmend_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "walk");
		melee_fragment_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "melee");
		hit_reaction_fwd_fragment_id_ = DevelopmentTools::find_fragment_id(*(*controller_definition_), "hit_reaction_fwd");

		idle_action_ = DevelopmentTools::make_animation_action(0, idle_fragmend_id_, IAction::Interruptable);
		(*action_controller_)->Queue(*idle_action_);*/
	}

	void satyr::process_event(const SEntityEvent& event)
	{
		/*if (is_dead_)
			return;

		const auto parent = DevelopmentTools::get_parent(*(*entity_));

		switch (event.event) {
		case Cry::Entity::EEvent::Update:
		{
			if (DevelopmentTools::get_physics_status<pe_status_living>(*parent).vel.len2() >= 0.1f) {
				if (is_idle_) {
					is_idle_ = false;

					walk_action_ = DevelopmentTools::make_animation_action(10, walk_fragmend_id_, IAction::Interruptable);
					(*action_controller_)->Queue(*walk_action_);
				}
			}
			else {
				if (walk_action_) {
					walk_action_->Stop();
					walk_action_.reset();
				}

				is_idle_ = true;
			}

			if (is_attacking_) {
				is_attacking_ = false;

				tls::systems::boomer_shooter_event_system_t::instance().send<attack_event>(
						parent->GetId()
					,	attack_state::attack_to_front
				);

				attacking_action_ = DevelopmentTools::make_animation_action(20, melee_fragment_id_);
				(*action_controller_)->Queue(*attacking_action_);
			}

			if (is_stunned_) {
				is_stunned_ = false;

				if (attacking_action_)
					attacking_action_->Stop();

				stunned_action_ = DevelopmentTools::make_animation_action(30, hit_reaction_fwd_fragment_id_);
				(*action_controller_)->Queue(*stunned_action_);
			}

			if (apply_root_motion_) {
				const auto character_instance = DevelopmentTools::get_character_from_entity(*(*entity_), 0);
				const auto current_rotation = (*entity_)->GetWorldRotation();
				const auto out_velocity = current_rotation * character_instance->GetISkeletonAnim()->GetCurrentVelocity();
				DevelopmentTools::move_entity_by_physics(*parent, out_velocity);
			}
		}
		break;

		case Cry::Entity::EEvent::AnimationEvent:
		{
			const auto animation_event = DevelopmentTools::make_ptr(reinterpret_cast<const AnimEventInstance*>(event.nParam[0]));
			const auto character = DevelopmentTools::make_ptr(reinterpret_cast<const ICharacterInstance*>(event.nParam[1]));
			if (stricmp(animation_event->m_EventName, "melee") == 0) {
				const auto bone_id = character->GetIDefaultSkeleton().GetJointIDByName(animation_event->m_BonePathName);
				const auto bone_transform = character->GetISkeletonPose()->GetAbsJointByID(bone_id);
				const auto melee_location = (*entity_)->GetWorldTM() * bone_transform.t;
				const auto min_box = melee_location + (DevelopmentTools::make_unit_vector3() * -1.0f);
				const auto max_box = melee_location + DevelopmentTools::make_unit_vector3();
				const auto entities_in_box = DevelopmentTools::get_entities_in_box(min_box, max_box, ent_living);
				for (const auto physical_entity : entities_in_box) {
					const auto entity = DevelopmentTools::search_entity_by_physics(physical_entity);
					auto& event_system = BoomerShooterEventSystem::instance();
					if (const auto child = DevelopmentTools::get_child(*entity)) {
						if ((*entity_)->GetId() == child->GetId())
							continue;

						event_system.send(child->GetId(), ExplosiveDamageEvent{ melee_location, ZERO, *child, *(*entity_), 35 });

						const auto impulse_direction = (*entity_)->GetForwardDir();
						DevelopmentTools::impulse_entity_by_physics(*entity, melee_location, impulse_direction * 850.0f);
					}

					tls::utils::shake_params shaking{ 8.55f, 14.55f, 0.09153f, 0.11153f, 0.15f };
					event_system.send(entity->GetId(), ShakeEvent{ shaking });
				}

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
		}*/
	}
}	// namespace user_code::animation