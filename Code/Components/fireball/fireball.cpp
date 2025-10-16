#include "fireball.h"
#include "Components/dynamic_mesh/dynamic_mesh.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>
#include <DefaultComponents/Effects/ParticleComponent.h>

void register_fireball_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::fireball));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_fireball_component);
	
namespace components {
	void ReflectType(Schematyc::CTypeDesc<fireball>& desc)
	{
		desc.SetGUID("{6AAA6F1E-3C39-4BB6-AC95-0B00F63F3E77}"_cry_guid);
		desc.SetEditorCategory("Stage Elements");
		desc.SetName(Schematyc::CTypeName("fireballcomponent"));
		desc.SetLabel("Fireball");
		desc.SetDescription("Fireball");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton });
	}
	
	void fireball::Initialize()
	{
		const auto mesh_params = tls::utils::mesh_params{
				"%ENGINE%/EngineAssets/Objects/primitive_sphere.cgf"
			,	"objects/stage_elements/fireball/fireball.mtl"
			,	255
			,	40
			,	false
		};

		const auto simulation_params = tls::utils::simulation_params{
				DevelopmentTools::make_zero_vector3()
			,	0.02f
			,	0.04f
			,	0.1f
			,	1.0f
			,	0.6f
			,	false
			,	false
		};

		const auto mesh = DevelopmentTools::create_component_to_entity<components::dynamic_mesh>(*m_pEntity);
		mesh->set_mesh_params(mesh_params);
		mesh->set_simulation_params(simulation_params);
		mesh->load_mesh();

		using particle_component = Cry::DefaultComponents::CParticleComponent;
		const auto particle = DevelopmentTools::create_component_to_entity<particle_component>(*m_pEntity);
		particle->SetEffectName("objects/effects/fireball_trail/fireball_trail.pfx");
		particle->LoadEffect(true);

		m_pEntity->SetTimer(this, GetEntityId(), GetGUID(), 'life', 10000);
	}
	
	void fireball::ProcessEvent(const SEntityEvent& event)
	{
		DevelopmentTools::destroy_entity_by_id(GetEntityId());
		DevelopmentTools::play_3d_sound("small_explosion", m_pEntity->GetWorldPos(), INVALID_ENTITYID);
	}

	Cry::Entity::EventFlags fireball::GetEventMask() const
	{
		return Cry::Entity::EEvent::PhysicsThreadCollision | Cry::Entity::EEvent::TimerExpired;
	}
}	// namespace components