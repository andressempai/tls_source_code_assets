#ifndef USER_CODE_BODY_ENEMY_H
#define USER_CODE_BODY_ENEMY_H

#include "Utils/ObjectPointer.h"
#include "Components/living_physic/living_physic.h"
#include "Components/skeletal_mesh/skeletal_mesh.h"
#include "Components/animation/animation.h"
#include "Components/body/body.h"
#include "Components/behavior_tree/behavior_tree.h"
#include "GamePlugin.h"
#include "TimerManager.h"
#include "EventSystem.h"
#include "systems/body_system.h"
#include "systems/event_system.h"
#include "systems/enemy_system.h"
#include "DevelopmentTools.h"

#include <CryAISystem/Components/IEntityNavigationComponent.h>

namespace user_code::body {
	template <typename body_t>
	class enemy {
	public:
		void initialize(IEntity** entity)
		{
			entity_ = entity;

			auto& body = tls::systems::body_system::instance().create_body<body_t>((*entity_)->GetId());
			auto& body_part = std::get<body_t>(body);
			body_ = std::addressof(body_part);
		}

		void on_shutdown()
		{
			tls::systems::body_system::instance().remove_body((*entity_)->GetId());
		}

		void subscribe_to_game_events()
		{
			using namespace DevelopmentTools;

			auto& event_system = BoomerShooterEventSystem::instance();

			const auto entity_id = (*entity_)->GetId();
			event_system.subscribe<PointDamageEvent>(entity_id, [this](const EventBase& event)
			{
				const auto& damage_event = static_cast<const PointDamageEvent&>(event);
				last_contact_impulse_ = damage_event.contact_impulse_;

				body_->impact_damage(
						damage_event.damaged_entity_
					,	damage_event.damaged_causer_entity_
					,	damage_event.impacts_points_[0]
					,	damage_event.impact_direction_
					,	damage_event.part_ids_[0]
					,	damage_event.damage_
					,	*body_
				);
			});

			event_system.subscribe<ExplosiveDamageEvent>(entity_id, [this](const EventBase& event)
			{
				const auto& damage_event = static_cast<const ExplosiveDamageEvent&>(event);
				last_contact_impulse_ = damage_event.explosion_impulse_;

				body_->explosion_damage(
						damage_event.damaged_entity_
					,	damage_event.damaged_causer_entity_
					,	damage_event.origin_
					,	damage_event.direction_
					,	damage_event.damage_
				);
			});

			event_system.subscribe<DeadEvent>(entity_id, [this](const EventBase& event)
			{
				using collision_avoidance = IEntityNavigationComponent::SCollisionAvoidanceProperties;

				const auto& dead_event = static_cast<const DeadEvent&>(event);
				auto& dead_entity = dead_event.dead_entity_.get();

				if (not is_dead_) {
					parent_entity_ = get_parent(dead_entity);

					detach_entity_from_parent(dead_entity);
					get_component_from_entity<components::animation>(dead_entity)->release_mannequin();
					get_component_from_entity<components::behavior_tree>(dead_entity)->stop_behavior_tree();

					get_component_from_entity<components::living_physics>(*parent_entity_)->release_physical_entity();

					collision_avoidance collision_avoidance_properties{};
					collision_avoidance_properties.type = collision_avoidance::EType::Passive;
					get_component_from_entity<IEntityNavigationComponent>(*parent_entity_)
						->SetCollisionAvoidanceProperties(collision_avoidance_properties);

					const auto wave_manager = DevelopmentTools::search_entity_by_name("wave_manager");
					tls::systems::boomer_shooter_event_system_t::instance().send<death_event>(wave_manager->GetId());
					CGamePlugin::GetInstance()->count_enemy_death();

					is_dead_ = true;
				}

				if (not TimerManager::instance().is_timer_active(dead_timer_id_))
					TimerManager::instance().make_timer(dead_timer_id_, 10.0f, false, [this, &dead_entity]()
					{
						get_component_from_entity<components::skeletal_mesh>(dead_entity)->release_character();
						get_component_from_entity<components::body>(dead_entity)->release_body();

						systems::enemy_system::instance().recycle(
							systems::enemy_system::make_entity_pair(
									parent_entity_
								,	DevelopmentTools::make_ptr(&dead_entity)
							)
						);
					});

				if (not has_physic_type(*dead_entity.GetPhysicalEntity(), PE_ARTICULATED)) {
					destroy_physics(dead_entity, 0);

					SEntityPhysicalizeParams params{};
					params.type = PE_ARTICULATED;
					params.nSlot = 0;
					params.nLod = 1;
					params.fStiffnessScale = 1.0f;
					params.mass = 71.0f;
					params.nFlagsAND = aef_recorded_physics;
					create_physics(dead_entity, params);

					auto collision_class_params = get_physics_params<pe_params_collision_class>(dead_entity);
					collision_class_params.collisionClassOR.ignore = collision_class_living;
					update_physics_params(dead_entity, collision_class_params);
				}
				
				impulse_entity_by_physics(
						dead_entity
					,	dead_event.hit_point_
					,	dead_event.hit_direction_.normalized() * last_contact_impulse_
					,	dead_event.part_id_
				);
			});
		}

		void unsubscribe_to_game_events()
		{
			const auto entity_id = (*entity_)->GetId();
			BoomerShooterEventSystem::instance().unsubscribe<PointDamageEvent>(entity_id);
			BoomerShooterEventSystem::instance().unsubscribe<ExplosiveDamageEvent>(entity_id);
			BoomerShooterEventSystem::instance().unsubscribe<DeadEvent>(entity_id);
		}

	private:
		IEntity** entity_{};
		ObjectPointer<body_t> body_{};
		ObjectPointer<IEntity> parent_entity_{};
		TimerId dead_timer_id_{};
		f32 last_contact_impulse_{};
		bool is_dead_{};
	};
}	// namespace user_code::animation

#endif // !USER_CODE_BODY_ENEMY_H