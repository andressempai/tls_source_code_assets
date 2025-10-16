#include "player.h"
#include "Components/input/input.h"
#include "GamePlugin.h"
#include "EventSystem.h"
#include "systems/body_system.h"
#include "systems/event_system.h"
#include "systems/ui_system.h"
#include "DevelopmentTools.h"

namespace user_code::body {
	void player::initialize(IEntity** entity)
	{
		entity_ = entity;

		auto& body = tls::systems::body_system::instance().create_body<player_spine>((*entity_)->GetId());
		auto& body_part = std::get<player_spine>(body);
		body_ = std::addressof(body_part);

		auto& ui_system = tls::systems::boomer_shooter_ui_system_t::instance();
		ui_system.call_ui_function<player_hud>("update_health_pack", body_part.health_pack_.health());

		int32 hardness{};
		if (body_part.armor_)
			hardness = body_part.armor_->hardness();

		ui_system.call_ui_function<player_hud>("update_armor_hardness", hardness);
	}

	void player::on_shutdown()
	{
		tls::systems::body_system::instance().remove_body((*entity_)->GetId());
	}

	void player::subscribe_to_game_events()
	{
		const auto entity_id = (*entity_)->GetId();
		auto& event_system = tls::systems::boomer_shooter_event_system_t::instance();
		event_system.subscribe<heal_event>(entity_id, [this](tls::utils::health_pack health_pack_)
		{
			const auto result = body_->heal(health_pack_);
			if (result) {
				tls::systems::boomer_shooter_ui_system_t::instance().call_ui_function<player_hud>(
						"update_health_pack"
					,	body_->health_pack_.health()
				);
			}

			return result;
		});

		event_system.subscribe<repair_armor_event>(entity_id, [this](tls::utils::armor armor)
		{
			const auto result = body_->repair_armor(armor);
			if (result) {
				tls::systems::boomer_shooter_ui_system_t::instance().call_ui_function<player_hud>(
						"update_armor_hardness"
					,	body_->armor_->hardness()
				);
			}

			return result;
		});

		BoomerShooterEventSystem::instance().subscribe<PointDamageEvent>(entity_id, [=](const EventBase& event)
		{
			const auto& point_damage_event = static_cast<const PointDamageEvent&>(event);
			body_->impact_damage(
					point_damage_event.damaged_entity_
				,	point_damage_event.damaged_causer_entity_
				,	point_damage_event.impacts_points_[0]
				,	point_damage_event.impact_direction_
				,	point_damage_event.part_ids_[0]
				,	point_damage_event.damage_
				,	*body_
			);

			auto& ui_system = tls::systems::boomer_shooter_ui_system_t::instance();
			ui_system.call_ui_function<player_hud>("update_health_pack", body_->health_pack_.health());

			int32 hardness{};
			if (body_->armor_)
				hardness = body_->armor_->hardness();

			ui_system.call_ui_function<player_hud>("update_armor_hardness", hardness);
		});

		BoomerShooterEventSystem::instance().subscribe<ExplosiveDamageEvent>(entity_id, [=](const EventBase& event)
		{
			const auto& damage_event = static_cast<const ExplosiveDamageEvent&>(event);
			body_->explosion_damage(
					damage_event.damaged_entity_
				,	damage_event.damaged_causer_entity_
				,	damage_event.origin_
				,	damage_event.direction_
				,	damage_event.damage_
			);

			auto& ui_system = tls::systems::boomer_shooter_ui_system_t::instance();
			ui_system.call_ui_function<player_hud>("update_health_pack", body_->health_pack_.health());

			int32 hardness{};
			if (body_->armor_)
				hardness = body_->armor_->hardness();

			ui_system.call_ui_function<player_hud>("update_armor_hardness", hardness);

			if (not body_->health_pack_.is_empty())
				DevelopmentTools::play_2d_sound("player_injured");
		});

		BoomerShooterEventSystem::instance().subscribe<DeadEvent>(entity_id, [this](const EventBase& event)
		{
			const auto& dead_event = static_cast<const DeadEvent&>(event);
			if (const auto parent_entity = DevelopmentTools::get_parent(dead_event.dead_entity_)) {
				if (DevelopmentTools::entity_has_component<components::input>(*parent_entity))
					parent_entity->RemoveComponent<components::input>();

				BoomerShooterEventSystem::instance().send(
						parent_entity->GetId()
					,	DeadEvent{ ZERO, ZERO, *parent_entity, dead_event.dead_causer_entity_, 0 }
				);
			}

			const auto child_count = dead_event.dead_entity_.get().GetChildCount();
			for (uint32 i = 0; i < child_count; ++i)
				if (const auto child = dead_event.dead_entity_.get().GetChild(i))
					DevelopmentTools::destroy_entity_by_id(child->GetId());

			DevelopmentTools::destroy_entity_by_id(dead_event.dead_entity_.get().GetId());

			TimerManager::instance().make_timer(dead_timer_id_, 2.0f, false, []()
			{
				const auto time_elapsed = CGamePlugin::GetInstance()->time_elapsed();

				auto& ui_system = tls::systems::boomer_shooter_ui_system_t::instance();
				ui_system.stack_user_interface<dead_menu>();
				ui_system.call_ui_function<dead_menu>("time_survived", time_elapsed % 60, time_elapsed / 60);
				ui_system.call_ui_function<dead_menu>("enemies_killed", CGamePlugin::GetInstance()->enemies_killed());
			});

			DevelopmentTools::play_2d_sound("player_dead");
			CGamePlugin::GetInstance()->stop_update_time_elapsed();
		});
	}

	void player::unsubscribe_to_game_events()
	{
		const auto entity_id = (*entity_)->GetId();
		BoomerShooterEventSystem::instance().unsubscribe<PointDamageEvent>(entity_id);
		BoomerShooterEventSystem::instance().unsubscribe<ExplosiveDamageEvent>(entity_id);
		BoomerShooterEventSystem::instance().unsubscribe<DeadEvent>(entity_id);
	}
}	// namespace user_code::body