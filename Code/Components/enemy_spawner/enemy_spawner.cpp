#include "enemy_spawner.h"
#include "Components/living_physic/living_physic.h"
#include "Components/skeletal_mesh/skeletal_mesh.h"
#include "Components/animation/animation.h"
#include "Components/body/body.h"
#include "Components/orient/orient.h"
#include "Components/behavior_tree/behavior_tree.h"
#include "user_code/animation_user_code/perderos.h"
#include "user_code/animation_user_code/satyr.h"
#include "user_code/animation_user_code/zombie.h"
#include "user_code/body_user_code/enemy.h"
#include "Datas/CharacterData.h"
#include "systems/event_system.h"
#include "systems/enemy_system.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>
#include <CryAISystem/Components/IEntityNavigationComponent.h>

enum struct enemy_types : uint8 {
		zombie
	,	perderos
};

SERIALIZATION_ENUM_BEGIN(enemy_types, "Enemy Type")
SERIALIZATION_ENUM(enemy_types::zombie, "zombie", "Zombie")
SERIALIZATION_ENUM(enemy_types::perderos, "perderos", "Perderos")
SERIALIZATION_ENUM_END()

namespace components {
	void register_enemy_spawner_component(Schematyc::IEnvRegistrar& registrar)
	{
		registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(enemy_spawner_component));
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_enemy_spawner_component);

	void ReflectType(Schematyc::CTypeDesc<enemy_spawner_component>& desc)
	{
		desc.SetGUID("{2B05E00C-6AEB-4065-81F0-5AEB1A82DA80}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("enemyspawnercomponent"));
		desc.SetLabel("Enemy Spawner");
		desc.SetDescription("Spawns enemies in certain amount of waves");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
		desc.AddMember(
				&enemy_spawner_component::waves_
			,	'waco'
			,	"waves"
			,	"Waves"
			,	"Waves to spawn enemies from"
			,	enemy_spawner_component::wave_container_type{}
		);
	}

	void enemy_spawner_component::Initialize()
	{
		wave_manager_ = DevelopmentTools::search_entity_by_name("wave_manager");

		auto& event_system = tls::systems::boomer_shooter_event_system_t::instance();
		const auto node_id = GetEntityId();
		event_system.add_entity(node_id);
		event_system.subscribe<wave_start_event>(node_id, [this]
		{
			update_current_wave_information();
			wave_state_ = executing;

			return current_wave_max_enemies_;
		});

		update_current_wave_information();
	}

	void enemy_spawner_component::ProcessEvent(const SEntityEvent& event)
	{
		using namespace tls::systems;

		switch (event.event) {
		case Cry::Entity::EEvent::EditorPropertyChanged:
		{
			update_current_wave_information();
		}
		break;

		case Cry::Entity::EEvent::Update:
		{
	#ifndef RELEASE
			if (gEnv->IsEditing())
				break;
	#endif // !RELEASE

			if (wave_state_ == completed)
				break;

			if (current_wave_enemy_index_ >= current_wave_max_enemies_) {
				CRY_ASSERT(wave_manager_, "Wave manager not found");
	
				++all_waves_iterator_;
				wave_state_ = completed;
				boomer_shooter_event_system_t::instance().send<wave_completed_event>(wave_manager_->GetId(), id_);
	
				break;
			}

			if (current_wave_->can_spawn_instantly_) {
				timer_ = 0.0f;
				current_wave_->can_spawn_instantly_ = false;
			}

			if (timer_ > 0.0f) {
				timer_ -= event.fParam[0];
				break;
			}

			timer_ = spawn_interval_;
			switch (current_wave_->enemies_[current_wave_enemy_index_]) {
			case enemy_types::zombie:
			{
				auto spawn_params = SEntitySpawnParams{};
				spawn_params.vPosition = m_pEntity->GetWorldPos();
				spawn_params.qRotation = m_pEntity->GetWorldRotation();
				const auto [physics_entity, mesh_entity] = systems::enemy_system::instance().create_enemy(spawn_params);
	
				const auto living_physics = get_or_create_component_to_entity<components::living_physics>(*physics_entity);
				living_physics->reset_with<Data::Zombie>();
	
				const auto orient = get_or_create_component_to_entity<components::orient>(*physics_entity);
				orient->reset();
	
				const auto navigation_component = get_or_create_component_to_entity<IEntityNavigationComponent>(*physics_entity);
				navigation_component->SetNavigationAgentType("MediumSizedCharacters");
	
				IEntityNavigationComponent::SMovementProperties movement_properties{};
				movement_properties.normalSpeed = 0.75f;
				movement_properties.minSpeed = 0.1f;
				movement_properties.maxSpeed = 1.15f;
				movement_properties.lookAheadDistance = 3.0f;
				navigation_component->SetMovementProperties(movement_properties);
	
				IEntityNavigationComponent::SCollisionAvoidanceProperties collision_avoidance_properties{};
				collision_avoidance_properties.radius = 0.6f;
				collision_avoidance_properties.height = 2.0f;
				navigation_component->SetCollisionAvoidanceProperties(collision_avoidance_properties);
	
				navigation_component->SetStateUpdatedCallback([physics_entity](const Vec3& velocity)
				{
					move_entity_by_physics(*physics_entity, velocity, gEnv->pTimer->GetFrameTime());
				});
	
				const auto skeletal_mesh = get_or_create_component_to_entity<components::skeletal_mesh>(*mesh_entity);
				skeletal_mesh->reset_with<Data::Zombie>();
	
				const auto animation = get_or_create_component_to_entity<components::animation>(*mesh_entity);
				animation->reset_with<Data::Zombie>(user_code::animation::zombie{});
	
				const auto body = get_or_create_component_to_entity<components::body>(*mesh_entity);
				body->reset_with<Data::Zombie>(user_code::body::enemy<zombie_pelvis>{});
	
				const auto behavior_tree = get_or_create_component_to_entity<components::behavior_tree>(*mesh_entity);
				behavior_tree->reset_with<Data::Zombie>();
			}

			break;

			case enemy_types::perderos:
			{
				auto spawn_params = SEntitySpawnParams{};
				spawn_params.vPosition = m_pEntity->GetWorldPos();
				spawn_params.qRotation = m_pEntity->GetWorldRotation();
				const auto [physics_entity, mesh_entity] = systems::enemy_system::instance().create_enemy(spawn_params);
	
				const auto living_physics = get_or_create_component_to_entity<components::living_physics>(*physics_entity);
				living_physics->reset_with<Data::Perderos>();
	
				const auto orient = get_or_create_component_to_entity<components::orient>(*physics_entity);
				orient->reset();
	
				const auto navigation_component = get_or_create_component_to_entity<IEntityNavigationComponent>(*physics_entity);
				navigation_component->SetNavigationAgentType("LargeSizedCharacters");
	
				IEntityNavigationComponent::SMovementProperties movement_properties{};
				movement_properties.normalSpeed = 8.35f;
				movement_properties.minSpeed = 5.0f;
				movement_properties.maxSpeed = 8.5f;
				movement_properties.lookAheadDistance = 3.0f;
				navigation_component->SetMovementProperties(movement_properties);
	
				IEntityNavigationComponent::SCollisionAvoidanceProperties collision_avoidance_properties{};
				collision_avoidance_properties.radius = 1.35f;
				collision_avoidance_properties.height = 2.0f;
				navigation_component->SetCollisionAvoidanceProperties(collision_avoidance_properties);
	
				navigation_component->SetStateUpdatedCallback([physics_entity](const Vec3& velocity)
				{
					move_entity_by_physics(*physics_entity, velocity, gEnv->pTimer->GetFrameTime());
				});
	
				const auto skeletal_mesh = get_or_create_component_to_entity<components::skeletal_mesh>(*mesh_entity);
				skeletal_mesh->reset_with<Data::Perderos>();
	
				const auto animation = get_or_create_component_to_entity<components::animation>(*mesh_entity);
				animation->reset_with<Data::Perderos>(user_code::animation::perderos{});
	
				const auto body = get_or_create_component_to_entity<components::body>(*mesh_entity);
				body->reset_with<Data::Perderos>(user_code::body::enemy<perderos_pelvis>{});
	
				const auto behavior_tree = get_or_create_component_to_entity<components::behavior_tree>(*mesh_entity);
				behavior_tree->reset_with<Data::Perderos>();
			}
			break;

			}

			++current_wave_enemy_index_;
			DevelopmentTools::play_3d_sound("enemy_spawn", m_pEntity->GetWorldPos(), GetEntityId());
		}
		break;

		}
	}

	Cry::Entity::EventFlags enemy_spawner_component::GetEventMask() const
	{
		return Cry::Entity::EEvent::EditorPropertyChanged | Cry::Entity::EEvent::Update;
	}

	auto components::enemy_spawner_component::update_current_wave_information() -> void
	{
		current_wave_ = std::addressof(waves_.At(all_waves_iterator_));
		current_wave_enemy_index_ = 0;
		current_wave_max_enemies_ = current_wave_->enemies_.size();
		spawn_interval_ = current_wave_->spawn_interval_;
		timer_ = spawn_interval_;
	}
}	// namespace components