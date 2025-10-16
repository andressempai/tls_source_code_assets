#include "player.h"
#include "EventSystem.h"
#include "DevelopmentTools.h"

namespace user_code::animation {
	void player::subscribe_to_game_events()
	{
		const auto id = (*entity_)->GetId();
		BoomerShooterEventSystem::instance().subscribe<EquipWeaponEvent>(id, [&](const EventBase& event)
		{
			if (current_weapon_animation_tag_ != TAG_ID_INVALID)
				DevelopmentTools::set_animation_tag((*action_controller_), current_weapon_animation_tag_, false);

			const auto& equip_weapon_event = static_cast<const EquipWeaponEvent&>(event);
			current_weapon_animation_tag_ = DevelopmentTools::find_tag_id(
					*(*controller_definition_)
				,	equip_weapon_event.animation_tag_name_
			);
			DevelopmentTools::set_animation_tag((*action_controller_), current_weapon_animation_tag_, true);

			is_switching_weapon_ = true;
		});

		BoomerShooterEventSystem::instance().subscribe<ShakeEvent>(id, [&](const EventBase&)
		{
			if (shoot_action_)
				shoot_action_->ForceFinish();

			shoot_action_ = DevelopmentTools::make_animation_action(30, shoot_fragment_id_);
			(*action_controller_)->Queue(*shoot_action_);
		});

		BoomerShooterEventSystem::instance().subscribe<SwitchWeaponEvent>(id, [&](const EventBase&)
		{
			if (shoot_action_)
				shoot_action_->ForceFinish();

			lower_weapon_action_ = DevelopmentTools::make_animation_action(20, lower_weapon_fragment_id_);
			(*action_controller_)->Queue(*lower_weapon_action_);
		});
	}

	void player::unsubscribe_to_game_events()
	{
		const auto id = (*entity_)->GetId();
		BoomerShooterEventSystem::instance().unsubscribe<EquipWeaponEvent>(id);
		BoomerShooterEventSystem::instance().unsubscribe<ShakeEvent>(id);
		BoomerShooterEventSystem::instance().unsubscribe<SwitchWeaponEvent>(id);
	}

	void player::initialize(
			IEntity** entity
		,	const SControllerDef** controller_definition
		,	IActionController** action_controller
	)
	{
		entity_ = entity;
		controller_definition_ = controller_definition;
		action_controller_ = action_controller;

		const auto& controller_def = *(*controller_definition_);
		idle_fragmend_id_ = DevelopmentTools::find_fragment_id(controller_def, "idle");
		walk_fragmend_id_ = DevelopmentTools::find_fragment_id(controller_def, "walk");
		shoot_fragment_id_ = DevelopmentTools::find_fragment_id(controller_def, "shoot");
		lower_weapon_fragment_id_ = DevelopmentTools::find_fragment_id(controller_def, "lower");
		raise_weapon_fragment_id_ = DevelopmentTools::find_fragment_id(controller_def, "raise");

		current_weapon_animation_tag_ = DevelopmentTools::find_tag_id(controller_def, "Pistol");
		DevelopmentTools::set_animation_tag((*action_controller_), current_weapon_animation_tag_, true);

		idle_action_ = DevelopmentTools::make_animation_action(0, idle_fragmend_id_, IAction::Interruptable);
		current_action_ = idle_action_;
		(*action_controller_)->Queue(*current_action_);
	}

	void player::process_event(const SEntityEvent& event)
	{
		using namespace DevelopmentTools;

		const auto parent = get_parent(*(*entity_));
		if (not parent)
			return;

		if (get_physics_status<pe_status_living>(*parent).vel.len2() >= 5.0f) {
			if (is_idle_) {
				is_idle_ = false;

				walk_action_ = make_animation_action(10, walk_fragmend_id_, IAction::Interruptable);
				current_action_ = walk_action_;
				(*action_controller_)->Queue(*current_action_);
			}
		}
		else {
			if (walk_action_)
				walk_action_->Stop();

			is_idle_ = true;
			current_action_ = idle_action_;
		}

		if (is_switching_weapon_) {
			is_switching_weapon_ = false;

			raise_weapon_action_ = DevelopmentTools::make_animation_action(30, raise_weapon_fragment_id_);
			(*action_controller_)->Queue(*raise_weapon_action_);
		}

		if (raise_weapon_action_) {
			auto fragment_duration = 0.0f;
			auto transition_duration = 0.0f;
			(*action_controller_)->QueryDuration(*raise_weapon_action_, fragment_duration, transition_duration);

			const auto fragment_time = raise_weapon_action_->GetActiveTime();
			if (fragment_time > fragment_duration * 0.9f) {
				raise_weapon_action_->Stop();
				raise_weapon_action_.reset();

				BoomerShooterEventSystem::instance().send((*entity_)->GetId(), FinishSwitchWeaponEvent{});
			}
		}
	}
}	// namespace user_code::animation