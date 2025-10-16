#include "ammo_crate.h"
#include "Components/dynamic_mesh/dynamic_mesh.h"
#include "Components/rotation_movement/rotation_movement.h"
#include "Components/magazine/magazine.h"
#include "Types/inventory_types.h"
#include "systems/event_system.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

#include <algorithm>
#include <bitset>

void register_ammo_crate_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::ammo_crate));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_ammo_crate_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<ammo_crate>& desc)
	{
		desc.SetGUID("{B9199127-96AE-4461-896C-8793B0F3CBF1}"_cry_guid);
		desc.SetEditorCategory("Stage Elements");
		desc.SetName(Schematyc::CTypeName("ammocratecomponent"));
		desc.SetLabel("Ammo Crate");
		desc.SetDescription("This Component restore all ammunitions of the Main Player");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton });
		desc.AddMember(
				&ammo_crate::light_params_
			,	'lpar'
			,	"lightparams"
			,	"Light Params"
			,	"Parameters for the Light"
			,	tls::utils::light_params{}
		);

		desc.AddMember(
				&ammo_crate::collect_sound_
			,	'csnd'
			,	"collectsound"
			,	"Collect Sound"
			,	"Sound to play when collected"
			,	tls::utils::audio_trigger_params{}
		);

		desc.AddMember(
				&ammo_crate::respawn_time_
			,	'rstm'
			,	"respawntime"
			,	"Respawn Time"
			,	"Time to Respawn"
			,	60.0f
		);
	}
	
	void ammo_crate::respawn_immediately()
	{
		if (was_collected_) {
			TimerManager::instance().finish_timer(respawn_timer_id_);
			TimerManager::instance().remove_timer(respawn_timer_id_);
		}
	}
	
	void ammo_crate::Initialize()
	{
		using namespace DevelopmentTools;
	
		initial_transform_ = m_pEntity->GetWorldTM();
		
		load_light(
				*m_pEntity
			,	"ammo_crate_light"
			,	light_params_
			,	DevelopmentTools::make_vector3(0.0f, 0.0f, 0.5f)
			,	GetOrMakeEntitySlotId()
		);
	
		const auto mesh_params = tls::utils::mesh_params{
				"objects/stage_elements/ammo_crate/ammo_crate_closed.cgf"
			,	"objects/stage_elements/ammo_crate/ammo_crate.mtl"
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
	
		auto* const mesh = m_pEntity->GetOrCreateComponent<components::dynamic_mesh>();
		mesh->set_mesh_params(mesh_params);
		mesh->set_simulation_params(simulation_params);
		mesh->load_mesh();
	
		m_pEntity->GetOrCreateComponent<components::rotation_movement>();
	
		tls::systems::boomer_shooter_event_system_t::instance().add_entity(GetEntityId());
		tls::systems::boomer_shooter_event_system_t::instance().subscribe<collection_event>(GetEntityId(),
		[this](std::reference_wrapper<IEntity> collector_entity)
		{
			const auto inventory = get_component_from_entity<components::weapon_inventory>(collector_entity);
			CRY_ASSERT(inventory.get() != nullptr, "Collecting Entity must have a Weapon Inventory");
	
			std::bitset<components::weapon_inventory::size> do_weapon_require_ammunition{};
			auto index = 0;
			auto try_restore_ammunition = [&](const components::weapon_inventory::Box& weapon_box)
			{
				if (not weapon_box)
					return;
	
				const auto weapon_entity_id = std::visit([](const auto& box) { return box.weapon_id(); }, weapon_box.value());
				const auto weapon_entity = search_entity_by_id(weapon_entity_id);
				const auto weapon_magazine = get_component_from_entity<components::magazine>(*weapon_entity);
				CRY_ASSERT(weapon_magazine.get() != nullptr, "Weapon Entity must have a Magazine Component");
	
				if (not weapon_magazine->is_full()) {
					weapon_magazine->restore(1000);
					do_weapon_require_ammunition.set(index);
					++index;
				}
			};
			std::for_each(inventory->cbegin(), inventory->cend(), try_restore_ammunition);
	
			if (do_weapon_require_ammunition.any()) {
				CRY_ASSERT(collect_sound_.audio_id_ != CryAudio::InvalidControlId, "Collected Sound must have a Sound Trigger");
				play_2d_sound(collect_sound_.audio_id_);

				was_collected_ = true;
				m_pEntity->SetWorldTM(IDENTITY);
				m_pEntity->Invisible(true);
				TimerManager::instance().make_timer(respawn_timer_id_, respawn_time_.value, false, [this]()
				{
					was_collected_ = false;
					m_pEntity->SetWorldTM(initial_transform_);
					m_pEntity->Invisible(false);
				});
			}
		});
	}
	
	void ammo_crate::OnShutDown()
	{
		tls::systems::boomer_shooter_event_system_t::instance().remove_entity(GetEntityId());
		TimerManager::instance().remove_timer(respawn_timer_id_);
	}

	void ammo_crate::ProcessEvent(const SEntityEvent& event)
	{
		DevelopmentTools::load_light(
				*m_pEntity
			,	"ammo_crate_light"
			,	light_params_
			,	DevelopmentTools::make_vector3(0.0f, 0.0f, 0.5f)
			,	GetOrMakeEntitySlotId()
		);
	}

	Cry::Entity::EventFlags ammo_crate::GetEventMask() const
	{
		return Cry::Entity::EEvent::EditorPropertyChanged;
	}
}	// namespace components