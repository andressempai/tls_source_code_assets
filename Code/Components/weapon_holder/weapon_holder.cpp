#include "weapon_holder.h"
#include "Utils/all_weapon_list.h"
#include "EventSystem.h"
#include "systems/ui_system.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>

void register_weapon_holder_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::weapon_holder));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_weapon_holder_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<weapon_holder>& desc)
	{
		desc.SetGUID("{708A9FDA-1952-41B1-961E-0E97B46C7D49}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("weaponholdercomponet"));
		desc.SetLabel("Weapon Holder");
		desc.SetDescription("Allow Entity to Hold Weapons");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
	}

	template <typename weapon_t>
	bool has_weapon_type_impl(ObjectPointer<IEntity> entity)
	{
		return DevelopmentTools::entity_has_component<weapon_t>(*entity);
	}

	template <template <typename...> typename type_list_like_t, typename... weapon_t>
	bool has_weapon_type(ObjectPointer<IEntity> entity, type_list_like_t<weapon_t...>)
	{
		return (has_weapon_type_impl<weapon_t>(entity) or ...);
	}

	struct find_attachment_send_equip_event_and_update_player_hud {
		find_attachment_send_equip_event_and_update_player_hud(weapon_holder& obj, IEntity& gun)
			:	obj_{ obj }
			,	weapon_{ gun }
		{}

		template <typename weapon_t>
		bool operator()() const
		{
			if (DevelopmentTools::entity_has_component<weapon_t>(weapon_)) {
				obj_.equipped_weapon_grip_ = weapon_t::Data::grip_name_;

				BoomerShooterEventSystem::instance().send(
						obj_.GetEntityId()
					,	EquipWeaponEvent{ weapon_t::Data::animation_tag_name_ }
				);

				tls::systems::boomer_shooter_ui_system_t::instance().call_ui_function<player_hud>(
						"update_weapon_ammo_icon"
					,	static_cast<int32>(weapon_t::ammo_icon)
				);

				return true;
			}

			return false;
		}

		weapon_holder& obj_;
		IEntity& weapon_;
	};

	Cry::Entity::EventFlags weapon_holder::GetEventMask() const
	{
		return Cry::Entity::EEvent::ChildAttached | Cry::Entity::EEvent::Update;
	}

	void weapon_holder::ProcessEvent(const SEntityEvent& event)
	{
		switch (event.event) {
		case Cry::Entity::EEvent::ChildAttached:
		{
			const auto child_entity = DevelopmentTools::search_entity_by_id(static_cast<EntityId>(event.nParam[0]));
			if (not has_weapon_type(child_entity, tls::utils::all_weapon_list{}))
				break;

			if (current_weapon_) {
				current_weapon_->DetachThis(IEntity::ATTACHMENT_KEEP_TRANSFORMATION);
				current_weapon_->Invisible(true);
			}

			if (current_weapon_ = child_entity) {
				mp::for_each_type(
						find_attachment_send_equip_event_and_update_player_hud{ *this, *current_weapon_ }
					,	tls::utils::all_weapon_list{}
				);
				current_weapon_->Invisible(false);	
			}
		}
		break;

		case Cry::Entity::EEvent::Update:
		{
#ifndef RELEASE
			if (gEnv->IsEditing())
				break;
#endif // !RELEASE

			if (m_pEntity->IsGarbage())
				break;

			const auto character = DevelopmentTools::get_character_from_entity(*m_pEntity, 0);
			if (not character)
				return;

			if (current_weapon_) {
				const auto attachment_manager = DevelopmentTools::make_ptr(character->GetIAttachmentManager());
				if (const auto attachment = DevelopmentTools::make_ptr(attachment_manager->GetInterfaceByName(equipped_weapon_grip_.data())))
					current_weapon_->SetWorldTM(DevelopmentTools::make_matrix34(attachment->GetAttWorldAbsolute()));
			}
		}
		break;

		}
	}
}	// namespace components