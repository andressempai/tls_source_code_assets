#include "gun.h"
#include "Components/magazine/magazine.h"
#include "EventSystem.h"
#include "DevelopmentTools.h"

namespace user_code::animation {
	void gun::subscribe_to_game_events()
	{
		const auto id = (*entity_)->GetId();
		BoomerShooterEventSystem::instance().subscribe<BeforeSwitchWeaponEvent>(id, [this](const EventBase&)
		{
			if (shoot_action_)
				shoot_action_->ForceFinish();
		});

		BoomerShooterEventSystem::instance().subscribe<PullTriggerEvent>(id, [this](const EventBase&)
		{
			is_active_ = true;
		});

		BoomerShooterEventSystem::instance().subscribe<ReleaseTriggerEvent>(id, [this](const EventBase&)
		{
			is_active_ = false;
		});
	}

	void gun::unsubscribe_to_game_events()
	{
		const auto id = (*entity_)->GetId();
		BoomerShooterEventSystem::instance().unsubscribe<BeforeSwitchWeaponEvent>(id);
		BoomerShooterEventSystem::instance().unsubscribe<PullTriggerEvent>(id);
		BoomerShooterEventSystem::instance().unsubscribe<ReleaseTriggerEvent>(id);
	}

	void gun::initialize(
			IEntity** entity
		,	const SControllerDef** controller_definition
		,	IActionController** action_controller
	)
	{
		using namespace DevelopmentTools;

		entity_ = entity;
		controller_definition_ = controller_definition;
		action_controller_ = action_controller;

		idle_fragment_id_ = find_fragment_id(*(*controller_definition_), "idle");
		shoot_fragment_id_ = find_fragment_id(*(*controller_definition_), "shoot");

		set_animation_tag(*action_controller_, find_tag_id(*(*controller_definition_), tag_name_), true);

		idle_action_ = make_animation_action(0, idle_fragment_id_, IAction::Interruptable);
		(*action_controller_)->Queue(*idle_action_);
	}

	void gun::process_event(const SEntityEvent& event)
	{
		using namespace DevelopmentTools;

		if (event.event == Cry::Entity::EEvent::Update and is_active_) {
			if (TimerManager::instance().is_timer_active(cooldown_timer_id_))
				return;

			if (not is_automatic_)
				is_active_ = false;

			const auto magazine = get_component_from_entity<components::magazine>(*(*entity_));
			CRY_ASSERT(magazine, "Gun has no magazine component!");

			if (magazine->is_empty())
				return;

			if (shoot_action_)
				shoot_action_->ForceFinish();

			shoot_action_ = make_animation_action(10, shoot_fragment_id_);
			(*action_controller_)->Queue(*shoot_action_);

			const auto gunner_mesh = get_parent(*(*entity_));
			const auto gunner_physics = get_parent(*gunner_mesh);

			BoomerShooterEventSystem::instance().send(gunner_physics->GetId(), ShakeEvent{ shake_params_ });
			BoomerShooterEventSystem::instance().send(gunner_mesh->GetId(), ShakeEvent{});

			TimerManager::instance().make_timer(cooldown_timer_id_, cooldown_time_, false, nullptr);
		}
	}
}	// namespace user_code::animation