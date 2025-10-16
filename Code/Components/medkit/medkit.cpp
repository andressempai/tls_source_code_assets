#include "medkit.h"
#include "Components/dynamic_mesh/dynamic_mesh.h"
#include "Components/rotation_movement/rotation_movement.h"
#include "systems/event_system.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>
#include <DefaultComponents/Lights/PointLightComponent.h>

void register_medkit_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::medkit));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_medkit_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<medkit>& desc)
	{
		desc.SetGUID("{8AEB0A72-A76D-4565-9C5C-5AFC9F124122}"_cry_guid);
		desc.SetEditorCategory("Stage Elements");
		desc.SetName(Schematyc::CTypeName("medkitcomponent"));
		desc.SetLabel("MedKit");
		desc.SetDescription("Use to represent MedKit inside world.");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton });
		desc.AddMember(
				&medkit::health_pack_
			,	'hpac'
			,	"healthpack"
			,	"Health Pack"
			,	"Health Pack."
			,	tls::utils::large_health_pack
		);

		desc.AddMember(
				&medkit::respawn_time_
			,	'rspt'
			,	"respawntime"
			,	"Respawn Time"
			,	"Respawn Time."
			,	Schematyc::PositiveFloat{ 60.0f }
		);
	}
	
	void medkit::respawn_immediately()
	{
		if (was_collected_) {
			TimerManager::instance().finish_timer(respawn_timer_id_);
			TimerManager::instance().remove_timer(respawn_timer_id_);
		}
	}
	
	void medkit::Initialize()
	{
		initial_transforn_ = m_pEntity->GetWorldTM();
	
		const auto simulation_params = tls::utils::simulation_params{
				DevelopmentTools::make_zero_vector3()
			,	0.02f
			,	0.04f
			,	0.1f
			,	1.87f
			,	0.6f
			,	false
			,	false
		};

		const auto mesh_params = tls::utils::mesh_params{
				"objects/stage_elements/first_aid_kit/first_aid_kit.cgf"
			,	"objects/stage_elements/first_aid_kit/first_aid_kit.mtl"
			,	255
			,	100
			,	false
		};
	
		const auto mesh = m_pEntity->GetOrCreateComponent<components::dynamic_mesh>();
		mesh->set_simulation_params(simulation_params);
		mesh->set_mesh_params(mesh_params);
		mesh->load_mesh();
	
		auto* const point_light = m_pEntity->GetOrCreateComponent<Cry::DefaultComponents::CPointLightComponent>();
		auto& color_parameter = point_light->GetColorParameters();
		color_parameter.m_color = Col_Red;
		color_parameter.m_diffuseMultiplier = 3.0f;
	
		point_light->SetTransformMatrix(Matrix34::CreateTranslationMat(DevelopmentTools::make_vector3(0.0f, 0.0f, 0.5f)));
		point_light->Enable(true);
	
		m_pEntity->GetOrCreateComponent<components::rotation_movement>();
	
		tls::systems::boomer_shooter_event_system_t::instance().add_entity(GetEntityId());
		tls::systems::boomer_shooter_event_system_t::instance().subscribe<collection_event>(
				GetEntityId()
			,	[this](std::reference_wrapper<IEntity> collector_entity) { collect(collector_entity.get()); }
		);
	}
	
	void medkit::OnShutDown()
	{
		tls::systems::boomer_shooter_event_system_t::instance().remove_entity(GetEntityId());
		TimerManager::instance().remove_timer(respawn_timer_id_);
	}
	
	void medkit::collect(IEntity& other_entity)
	{
		if (tls::systems::boomer_shooter_event_system_t::instance().send<heal_event>(other_entity.GetId(), health_pack_)) {
			DevelopmentTools::play_2d_sound("medkit_medium");
			was_collected_ = true;
			m_pEntity->SetWorldTM(IDENTITY);
			m_pEntity->Invisible(true);
			TimerManager::instance().make_timer(respawn_timer_id_, respawn_time_.value, false, [this]()
			{
				was_collected_ = false;
				m_pEntity->SetWorldTM(initial_transforn_);
				m_pEntity->Invisible(false);
			});
		}
	}
}	// namespace components