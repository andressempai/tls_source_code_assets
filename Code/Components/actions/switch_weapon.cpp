#include "switch_weapon.h"
#include "EventSystem.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_switch_weapon_action_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(tls::actions::switch_weapon));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_switch_weapon_action_component);

namespace tls::actions {
	void ReflectType(Schematyc::CTypeDesc<switch_weapon>& desc)
	{
		desc.SetGUID("{31133E40-1ED8-462A-8091-65F3B2ECBACD}"_cry_guid);
		desc.SetEditorCategory("Game Actions");
		desc.SetName(Schematyc::CTypeName("switchweaponcomponent"));
		desc.SetLabel("Switch Weapon Component");
		desc.SetDescription("Allow Entity to Switching between Weapons (Iterate over Inventory or Select One)");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
	}

	void switch_weapon::switch_weapon_to(weapon_to_swich type)
	{
		input_actions_.set(static_cast<std::size_t>(type));
	}

	void switch_weapon::Initialize()
	{
		DevelopmentTools::add_action_listener(this, "player");

		BoomerShooterEventSystem::instance().subscribe<FinishSwitchWeaponEvent>(GetEntityId(), [this](const EventBase&)
		{
			is_switching_weapon_ = false;
		});
	}

	void switch_weapon::OnShutDown()
	{
		DevelopmentTools::remove_action_listener(this);
		BoomerShooterEventSystem::instance().unsubscribe<FinishSwitchWeaponEvent>(GetEntityId());
	}

	void switch_weapon::ProcessEvent(const SEntityEvent& event)
	{
		using weapon_inventory_component = components::weapon_inventory;

#ifndef RELEASE
		if (gEnv->IsEditing())
			return;
#endif // !RELEASE

		switch (event.event) {
		case Cry::Entity::EEvent::Update:
		{
			if (input_actions_.none())
				return;

			const auto inventory = DevelopmentTools::get_component_from_entity<weapon_inventory_component>(*m_pEntity);
			CRY_ASSERT(inventory, "The Entity must have a Weapon Inventory Component");

			gun_iterator_ = std::addressof(inventory->iterator());
			const auto temp = *gun_iterator_;
			const auto has_item = [](const weapon_inventory_component::Box& box)
			{
				return box.has_value();
			};

			if (input_actions_.test(static_cast<std::size_t>(weapon_to_swich::next_gun))) {
				if (*gun_iterator_ = std::find_if(std::next(*gun_iterator_), inventory->cend(), has_item);
					*gun_iterator_ == inventory->end())
					//	DE SER NECESARIO SE NECESITARIA OTRO FIND PARA BUSCAR UN ELEMENTO QUE CUMPLA CON EL PREDICATE
					//	A PARTIR DEL PRIMER ELEMENTO, SIMILAR A COMO SE HIZO EN PREVIOUS GUN.
					*gun_iterator_ = inventory->begin();
			}
			else if (input_actions_.test(static_cast<std::size_t>(weapon_to_swich::previous_gun))) {
				auto reverse_begin = std::make_reverse_iterator(std::next(*gun_iterator_));
				auto reverse_end = inventory->crend();
				if (auto iter = std::find_if(std::next(reverse_begin), reverse_end, has_item); iter == reverse_end) {
					if (auto i = std::find_if(inventory->crbegin(), reverse_end, has_item); i != reverse_end) {
						*gun_iterator_ = std::prev(i.base());
					}
				}
				else
					*gun_iterator_ = std::prev(iter.base());
			}
			else if (input_actions_.test(static_cast<std::size_t>(weapon_to_swich::pistol)))
				*gun_iterator_ = inventory->get<tls::utils::pistol_weapon_box>();
			else if (input_actions_.test(static_cast<std::size_t>(weapon_to_swich::shotgun)))
				*gun_iterator_ = inventory->get<tls::utils::shotgun_weapon_box>();
			else if (input_actions_.test(static_cast<std::size_t>(weapon_to_swich::rifle_m4)))
				*gun_iterator_ = inventory->get<tls::utils::rifle_m4_weapon_box>();
			else if (input_actions_.test(static_cast<std::size_t>(weapon_to_swich::double_barrel_shotgun)))
				*gun_iterator_ = inventory->get<tls::utils::double_barrel_shotgun_box>();

			auto before_attach_new_weapon = [this](auto&& weapon_box)
			{
				const auto gun = DevelopmentTools::search_entity_by_id(weapon_box.weapon_id());
				BoomerShooterEventSystem::instance().send(gun->GetId(), BeforeSwitchWeaponEvent{});
			};

			if (*gun_iterator_ != temp) {
				std::visit(before_attach_new_weapon, temp->value());
				BoomerShooterEventSystem::instance().send(GetEntityId(), SwitchWeaponEvent{ "" });

				is_switching_weapon_ = true;
			}

			input_actions_.reset();
		}
		break;

		case Cry::Entity::EEvent::AnimationEvent:
		{
			const auto* const animation_event = reinterpret_cast<const AnimEventInstance*>(event.nParam[0]);
			if (stricmp(animation_event->m_EventName, "finish_weapon_lower") == 0) {
				std::visit(
					[this](auto&& weapon_box)
					{
						m_pEntity->AttachChild(DevelopmentTools::search_entity_by_id(weapon_box.weapon_id()));
					}, (*gun_iterator_)->value()
				);
			}
		}
		break;
		}
	}

	Cry::Entity::EventFlags switch_weapon::GetEventMask() const
	{
		return Cry::Entity::EEvent::Update | Cry::Entity::EEvent::AnimationEvent;
	}

	void switch_weapon::OnAction(const ActionId& action, int activation_mode, float value)
	{
		if (is_switching_weapon_)
			return;

		if (activation_mode == eAAM_OnPress)
			if ((strcmp(action.c_str(), "equip_next_gun") == 0))
				input_actions_.set(static_cast<std::size_t>(weapon_to_swich::next_gun));
			else if ((strcmp(action.c_str(), "equip_previous_gun") == 0))
				input_actions_.set(static_cast<std::size_t>(weapon_to_swich::previous_gun));
			else if ((strcmp(action.c_str(), "equip_pistol") == 0))
				input_actions_.set(static_cast<std::size_t>(weapon_to_swich::pistol));
			else if ((strcmp(action.c_str(), "equip_shotgun") == 0))
				input_actions_.set(static_cast<std::size_t>(weapon_to_swich::shotgun));
			else if ((strcmp(action.c_str(), "equip_rifle") == 0))
				input_actions_.set(static_cast<std::size_t>(weapon_to_swich::rifle_m4));
			else if ((strcmp(action.c_str(), "equip_double_barrel_shotgun") == 0))
				input_actions_.set(static_cast<std::size_t>(weapon_to_swich::double_barrel_shotgun));
	}
}	// namespace tls::actions