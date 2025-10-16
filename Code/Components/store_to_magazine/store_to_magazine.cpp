#include "store_to_magazine.h"
#include "Components/magazine/magazine.h"
#include "types/inventory_types.h"
#include "systems/event_system.h"
#include "Utils/all_ammunition_list.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_store_to_magazine_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::store_to_magazine));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_store_to_magazine_component);

void ReflectType(Schematyc::CTypeDesc<string>& desc)
{
	desc.SetGUID("{198A9805-19E4-4782-BDD1-DE518249EE50}"_cry_guid);
}

namespace components {
	void ReflectType(Schematyc::CTypeDesc<store_to_magazine>& desc)
	{
		desc.SetGUID("{81ACD353-7F91-4361-8D87-ABAC7FC16284}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("storetomagazinecomponent"));
		desc.SetLabel("Store to Magazine");
		desc.SetDescription("Allow Ammunition to be Store inside Weapon Magazine when this entity is Collected");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton });
		desc.AddMember(
				&store_to_magazine::audio_trigger_params_
			,	'audp'
			,	"audiotriggerparams"
			,	"Audio Trigger Params"
			,	"Parameters for Audio Trigger"
			,	tls::utils::audio_trigger_params{}
		);
	}

	template <typename ammo_component_t>
	bool store_in_magazine_impl(IEntity& collecting_entity, IEntity& ammo_entity, const string& audio_name)
	{
		if (DevelopmentTools::entity_has_component<ammo_component_t>(ammo_entity)) {
			const auto inventory = DevelopmentTools::get_component_from_entity<components::weapon_inventory>(collecting_entity);
			CRY_ASSERT(inventory.get() != nullptr, "Collecting Entity must have a Weapon Inventory");
		
			using ammo_component_tag = typename ammo_component_t::Tag;
			const auto weapon_iterator = inventory->get<tls::utils::weapon_box<ammo_component_tag>>();
			const auto weapon_box = std::get<tls::utils::weapon_box<ammo_component_tag>>((*weapon_iterator).value());
			const auto weapon_entity = DevelopmentTools::search_entity_by_id(weapon_box.weapon_id());
			const auto weapon_magazine = DevelopmentTools::get_component_from_entity<components::magazine>(*weapon_entity);
			CRY_ASSERT(weapon_magazine.get() != nullptr, "Weapon Entity must have a Magazine Component");
		
			if (not weapon_magazine->is_full()) {
				static constexpr auto max_bullet_to_add = 1000;
				weapon_magazine->restore(max_bullet_to_add);

				DevelopmentTools::play_2d_sound(audio_name.c_str());
				DevelopmentTools::destroy_entity_by_id(ammo_entity.GetId());

				return true;
			}
		}

		return false;
	}

	template <template <typename...> typename type_list_like_t, typename... ammo_component_t>
	void store_in_magazine(
			IEntity& collecting_entity
		,	IEntity& ammo_entity
		,	const string& audio_name
		,	type_list_like_t<ammo_component_t...>
	)
	{
		(store_in_magazine_impl<ammo_component_t>(collecting_entity, ammo_entity, audio_name) || ...);
	}

	void store_to_magazine::Initialize()
	{
		tls::systems::boomer_shooter_event_system_t::instance().subscribe<collection_event>(GetEntityId(),
		[this](std::reference_wrapper<IEntity> collector_entity)
		{
			store_in_magazine(
					collector_entity.get()
				,	*m_pEntity
				,	audio_trigger_params_.collected_audio_trigger_name_
				,	tls::utils::all_ammunition_list{}
			);
		});
	}
}	// namespace components