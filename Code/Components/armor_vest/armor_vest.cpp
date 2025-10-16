#include "armor_vest.h"
#include "Components/dynamic_mesh/dynamic_mesh.h"
#include "Components/rotation_movement/rotation_movement.h"
#include "systems/event_system.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>
#include <DefaultComponents/Lights/PointLightComponent.h>

void register_armor_vest_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::armor_vest));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_armor_vest_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<armor_vest>& desc)
	{
		desc.SetGUID("{B2C735DE-3EAB-4671-B0F1-86C0A99958E8}"_cry_guid);
		desc.SetEditorCategory("Stage Elements");
		desc.SetName(Schematyc::CTypeName("armorcomponent"));
		desc.SetLabel("Armor");
		desc.SetDescription("Use to represent an Armor inside World.");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton });
		desc.AddMember(
				&armor_vest::armor_
			,	'armo'
			,	"armor"
			,	"Armor"
			,	"Armor Configuration."
			,	tls::utils::large_armor
		);
	
		desc.AddMember(
				&armor_vest::respawn_time_
			,	'rstm'
			,	"respawntime"
			,	"Respawn Time"
			,	"Time to Respawn"
			,	60.0f
		);
	}
	
	void armor_vest::respawn_immediately()
	{
		if (was_collected_) {
			TimerManager::instance().finish_timer(respawn_timer_id_);
			TimerManager::instance().remove_timer(respawn_timer_id_);
		}
	}
	
	void armor_vest::Initialize()
	{
		initial_transforn_ = m_pEntity->GetWorldTM();
	
		const auto mesh_params = tls::utils::mesh_params{
				"objects/stage_elements/armor/armor.cgf"
			,	"objects/stage_elements/armor/armor.mtl"
			,	255
			,	40
			,	false
		};
	
		const auto simulation_params = tls::utils::simulation_params{
				DevelopmentTools::make_zero_vector3()
			,	0.02f
			,	0.04f
			,	0.1f
			,	10.57f
			,	0.6f
			,	false
			,	false
		};
	
		auto* const mesh = m_pEntity->GetOrCreateComponent<components::dynamic_mesh>();
		mesh->set_mesh_params(mesh_params);
		mesh->set_simulation_params(simulation_params);
		mesh->load_mesh();
	
		auto* const point_light = m_pEntity->GetOrCreateComponent<Cry::DefaultComponents::CPointLightComponent>();
		auto& color_parameter = point_light->GetColorParameters();
		color_parameter.m_color = ColorF(0.0f, 1.0f, 0.0f);
		color_parameter.m_diffuseMultiplier = 3.0f;
	
		point_light->SetTransformMatrix(Matrix34::CreateTranslationMat(DevelopmentTools::make_vector3(0.0f, 0.0f, 0.5f)));
		point_light->Enable(true);
	
		m_pEntity->GetOrCreateComponent<components::rotation_movement>();
	
		auto& event_system = tls::systems::boomer_shooter_event_system_t::instance();
		event_system.add_entity(GetEntityId());
		event_system.subscribe<collection_event>(
				GetEntityId()
			,	[this](std::reference_wrapper<IEntity> collector_entity) { collect(collector_entity.get()); }
		);
	}
	
	void armor_vest::OnShutDown()
	{
		tls::systems::boomer_shooter_event_system_t::instance().remove_entity(GetEntityId());
		TimerManager::instance().remove_timer(respawn_timer_id_);
	}
	
	void armor_vest::collect(IEntity& other_entity)
	{
		if (tls::systems::boomer_shooter_event_system_t::instance().send<repair_armor_event>(other_entity.GetId(), armor_)) {
			DevelopmentTools::play_2d_sound("armor_chest");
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