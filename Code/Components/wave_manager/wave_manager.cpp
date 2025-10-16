#include "wave_manager.h"
#include "Components/enemy_spawner/enemy_spawner.h"
#include "Components/ammo_crate/ammo_crate.h"
#include "Components/armor_vest/armor_vest.h"
#include "Components/medkit/medkit.h"
#include "Components/weapons/shotgun_component.h"
#include "Components/weapons/rifle_m4_component.h"
#include "Components/weapons/double_barrel_shotgun.h"
#include "Components/actions/switch_weapon.h"
#include "Types/inventory_types.h"
#include "systems/event_system.h"
#include "Utils/volume_update_flag.h"
#include "DevelopmentTools.h"
#include "GamePlugin.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

template <typename component_t>
void initialize_weapon_component_and_store_into_inventory(IEntity& entity, components::weapon_inventory& inventory)
{
	entity.CreateComponent<component_t>();
	inventory.add_item(tls::utils::weapon_box<typename component_t::Tag>{ "", entity.GetId() });
}

void register_wave_manager_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::wave_manager_component));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_wave_manager_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<wave_manager_component>& desc)
	{
		desc.SetGUID("{A43CEAF1-FDAF-45B7-B44D-5C26C0DA4A3B}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("wavemanagercomponent"));
		desc.SetLabel("Wave Manager");
		desc.SetDescription("Manage the Waves of Enemies");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton });
		desc.AddMember(
				&wave_manager_component::time_before_start_new_wave_
			,	'tbst'
			,	"timebeforestartnewwave"
			,	"Time Before Start New Wave"
			,	"Time before start new wave"
			,	wave_manager_component::time_period{ 10.0f }
		);

		desc.AddMember(
				&wave_manager_component::time_before_give_reward_
			,	'tbgr'
			,	"timebeforegivereward"
			,	"Time Before Give Reward"
			,	"Time before give reward"
			,	wave_manager_component::time_period{ 5.0f }
		);
	}

	void wave_manager_component::Initialize()
	{
		// Temporary solution
			tls::systems::boomer_shooter_ui_system_t::instance().get_ui_element<reward_hud>().SetVisible(true);
		// End of temporary solution

		auto next_entity_linked = DevelopmentTools::get_entity_link_from_entity(*m_pEntity);
		while (next_entity_linked) {
			amount_of_linked_entities_++;
			next_entity_linked = next_entity_linked->next;
		}

		still_wave_start_entities_.reserve(amount_of_linked_entities_);

		auto& event_system = tls::systems::boomer_shooter_event_system_t::instance();
		const auto entity_id = GetEntityId();

		event_system.add_entity(entity_id);
		event_system.subscribe<wave_completed_event>(entity_id, [this](int32 id)
		{
			completed_enemy_spawner_mask_.set(id);

			auto next_entity_linked = DevelopmentTools::get_entity_link_from_entity(*m_pEntity);
			auto index = 0;
			while (next_entity_linked) {
				if (not completed_enemy_spawner_mask_.test(index++))
					return;

				next_entity_linked = next_entity_linked->next;
			}

			next_entity_linked = DevelopmentTools::get_entity_link_from_entity(*m_pEntity);
			while (next_entity_linked) {
				const auto linked_entity = DevelopmentTools::search_entity_by_id(next_entity_linked->entityId);
				const auto spawner_component =
					DevelopmentTools::get_component_from_entity<components::enemy_spawner_component>(*linked_entity);
				CRY_ASSERT(spawner_component, "Entity must have enemy_spawner_component");

				if (spawner_component->are_there_waves_to_start())
					still_wave_start_entities_.push_back(linked_entity);

				next_entity_linked = next_entity_linked->next;
			}
		});

		event_system.subscribe<death_event>(GetEntityId(), [&]
		{
			using ammo_crate_component = components::ammo_crate;
			using ammo_crate_comonent_ptr = ObjectPointer<ammo_crate_component>;
			using armor_vest_component = components::armor_vest;
			using armor_vest_component_ptr = ObjectPointer<armor_vest_component>;
			using medkit_component = components::medkit;
			using medkit_component_ptr = ObjectPointer<medkit_component>;

			const auto music_entity = DevelopmentTools::search_entity_by_name("music_entity");
			CRY_ASSERT(music_entity, "Music Entity must exist");

			--enemies_to_defeat_in_current_wave_;
			
			auto& ui_system = tls::systems::boomer_shooter_ui_system_t::instance();
			ui_system.call_ui_function<player_hud>("update_current_game_info", enemies_to_defeat_in_current_wave_, true);

			if (enemies_to_defeat_in_current_wave_ > 0)
				return;
			
			if (not still_wave_start_entities_.empty()) {
				DevelopmentTools::for_each_entity_with_component<ammo_crate_component>([](ammo_crate_comonent_ptr component)
				{
					component->respawn_immediately();
				});

				DevelopmentTools::for_each_entity_with_component<armor_vest_component>([](armor_vest_component_ptr component)
				{
					component->respawn_immediately();
				});

				DevelopmentTools::for_each_entity_with_component<medkit_component>([](medkit_component_ptr component)
				{
					component->respawn_immediately();
				});

				auto& timer_manager = TimerManager::instance();
				timer_manager.make_timer(new_wave_timer_id_, time_before_start_new_wave_, false, [this, music_entity]()
				{
					auto& event_system = tls::systems::boomer_shooter_event_system_t::instance();
					auto& ui_system = tls::systems::boomer_shooter_ui_system_t::instance();

					for (const auto entity : still_wave_start_entities_) {
						const auto spawner_component =
							DevelopmentTools::get_component_from_entity<components::enemy_spawner_component>(*entity);
						CRY_ASSERT(spawner_component, "Entity must have enemy_spawner_component");

						enemies_to_defeat_in_current_wave_ += event_system.send<wave_start_event>(entity->GetId());
						completed_enemy_spawner_mask_.reset(spawner_component->id());
					}
					
					still_wave_start_entities_.clear();
					CGamePlugin::GetInstance()->send_back_new_wave_timer_id();
					event_system.send<update_music_volume_event>(
							music_entity->GetId()
						,	tls::utils::volume_update_flag::increase
					);

					ui_system.call_ui_function<player_hud>("update_current_game_info", enemies_to_defeat_in_current_wave_, true);
					ui_system.call_ui_function<player_hud>("hide_force_new_wave_begin");
				});

				timer_manager.make_timer(give_reward_timer_id_, time_before_give_reward_, false, [this]()
				{
					const auto male_arms = DevelopmentTools::search_entity_by_name("male_arms");
					const auto child = DevelopmentTools::get_child(*male_arms);
					if (not child)
						return;
					
					const auto inventory =
						DevelopmentTools::get_component_from_entity<components::weapon_inventory>(*child);
					CRY_ASSERT(inventory, "Child Entity must have Weapon Inventory Component");

					const auto switch_weapon =
						DevelopmentTools::get_component_from_entity<tls::actions::switch_weapon>(*child);
					CRY_ASSERT(switch_weapon, "Child Entity must have SwitchWeapon Component");

					auto& ui_system = tls::systems::boomer_shooter_ui_system_t::instance();

					switch (reward_type_) {
					case reward_type::shotgun:
					{
						auto spawn_params = SEntitySpawnParams{};
						spawn_params.sName = "shotgun";
						if (const auto weapon = DevelopmentTools::create_entity(spawn_params)) {
							initialize_weapon_component_and_store_into_inventory<components::shotgun>(*weapon, *inventory);
							switch_weapon->switch_weapon_to(weapon_to_swich::shotgun);
						}

						ui_system.call_ui_function<reward_hud>("print_reward_message", "The Shotgun Arrive!");
						reward_type_ = reward_type::rifle;
					}
					break;

					case reward_type::rifle:
					{
						auto spawn_params = SEntitySpawnParams{};
						spawn_params.sName = "rifle_m4";
						if (const auto weapon = DevelopmentTools::create_entity(spawn_params)) {
							initialize_weapon_component_and_store_into_inventory<components::rifle_m4_component>(*weapon, *inventory);
							switch_weapon->switch_weapon_to(weapon_to_swich::rifle_m4);
						}
						
						ui_system.call_ui_function<reward_hud>("print_reward_message", "The Rifle M4 Arrive!");
						reward_type_ = reward_type::double_barrel_shotgun;
					}
					break;

					case reward_type::double_barrel_shotgun:
					{
						auto spawn_params = SEntitySpawnParams{};
						spawn_params.sName = "double_barrel_shotgun";
						if (const auto weapon = DevelopmentTools::create_entity(spawn_params)) {
							initialize_weapon_component_and_store_into_inventory<components::double_barrel_shotgun>(*weapon, *inventory);
							switch_weapon->switch_weapon_to(weapon_to_swich::double_barrel_shotgun);
						}

						ui_system.call_ui_function<reward_hud>("print_reward_message", "The Double Barrel Shotgun Arrive!");
						reward_type_ = reward_type::no_more;
					}
					break;

					}
				});

				CGamePlugin::GetInstance()->give_me_new_wave_timer_id(&new_wave_timer_id_);

				ui_system.call_ui_function<player_hud>("show_wave_completed", ++wave_amount_);
				ui_system.call_ui_function<player_hud>("show_force_new_wave_begin");
			}
			else {
#ifndef RELEASE
				CryWarning(VALIDATOR_MODULE_GAME, VALIDATOR_ERROR, "Game Over");
#endif // !RELEASE
			}

			event_system.send<update_music_volume_event>(music_entity->GetId(), tls::utils::volume_update_flag::reduce);
		});
	}

	void wave_manager_component::ProcessEvent(const SEntityEvent& event)
	{
		auto next_entity_linked = DevelopmentTools::get_entity_link_from_entity(*m_pEntity);
		while (next_entity_linked) {
			auto& event_system = tls::systems::boomer_shooter_event_system_t::instance();
			enemies_to_defeat_in_current_wave_ += event_system.send<wave_start_event>(next_entity_linked->entityId);
			next_entity_linked = next_entity_linked->next;
		}

		tls::systems::boomer_shooter_ui_system_t::instance().call_ui_function<player_hud>(
				"update_current_game_info"
			,	enemies_to_defeat_in_current_wave_
			,	true
		);
	}

	Cry::Entity::EventFlags wave_manager_component::GetEventMask() const
	{
		return Cry::Entity::EEvent::GameplayStarted;
	}
}	// namespace components