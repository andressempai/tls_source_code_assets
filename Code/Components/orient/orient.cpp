#include "orient.h"
#include "systems/event_system.h"
#include "EventSystem.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_orient_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::orient));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_orient_component)
	
namespace components {
	void ReflectType(Schematyc::CTypeDesc<orient>& desc)
	{
		desc.SetGUID("{B3696914-8F2F-4D6B-AE91-AD7CF3231DBC}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName{ "orientcomponent" });
		desc.SetLabel("Orient Component");
		desc.SetDescription("Orient Entity");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
	}
	
	void orient::reset()
	{
		attack_state_ = attack_state::attack_end;
		can_stop_transform_ = false;
	}

	void orient::Initialize()
	{
		using namespace tls::systems;
		boomer_shooter_event_system_t::instance().subscribe<attack_event>(GetEntityId(), [this](attack_state state)
		{
			attack_state_ = state;
		});

		BoomerShooterEventSystem::instance().subscribe<ApplyRootMotionEvent>(GetEntityId(), [this](const EventBase&)
		{
			can_stop_transform_ = true;
		});

		BoomerShooterEventSystem::instance().subscribe<DontApplyRootMotionEvent>(GetEntityId(), [this](const EventBase&)
		{
			can_stop_transform_ = false;
		});
	}

	void orient::OnShutDown()
	{
		BoomerShooterEventSystem::instance().unsubscribe<ApplyRootMotionEvent>(GetEntityId());
		BoomerShooterEventSystem::instance().unsubscribe<DontApplyRootMotionEvent>(GetEntityId());
	}
	
	void orient::ProcessEvent(const SEntityEvent& event)
	{
	#ifndef RELEASE
		if (gEnv->IsEditing())
			return;
	#endif // !RELEASE

		if (can_stop_transform_)
			return;

		if (const auto player_entity = DevelopmentTools::search_entity_by_name("male_arms")) {
			const auto player_position = player_entity->GetWorldPos();
			const auto current_position = m_pEntity->GetWorldPos();
			const auto current_rotation = m_pEntity->GetRotation();
			const auto direction_to_player = DevelopmentTools::calculate_direction_vector(
					player_position
				,	current_position
				,	DevelopmentTools::without_z_component{}
			);
			const auto target_rotation = Quat::CreateRotationVDir(direction_to_player);
	
			const auto living_status = DevelopmentTools::get_physics_status<pe_status_living>(*m_pEntity);
			if (living_status.vel.IsEquivalent(ZERO)) {
				if (attack_state_ == attack_state::attack_to_side)
					m_pEntity->SetRotation(Quat::CreateSlerp(current_rotation, target_rotation, 8.5f * event.fParam[0]));
	
				return;
			}
			
			if (attack_state_ == attack_state::attack_to_front)
				return;
			
			auto velocity = living_status.vel.normalized();
			velocity.z = 0.0f;
	
			const auto rotation_based_on_velocity = Quat::CreateRotationVDir(velocity);
			if (IsEquivalent(rotation_based_on_velocity, current_rotation))
				return;
	
			m_pEntity->SetRotation(Quat::CreateSlerp(current_rotation, rotation_based_on_velocity, 8.5f * event.fParam[0]));
		}
	}
	
	Cry::Entity::EventFlags orient::GetEventMask() const
	{
		return Cry::Entity::EEvent::Update;
	}
}	// namespace components