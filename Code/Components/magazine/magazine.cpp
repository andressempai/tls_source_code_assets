#include "magazine.h"
#include "EventSystem.h"
#include "systems/ui_system.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

#include <algorithm>

void register_magazine_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::magazine));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_magazine_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<magazine>& desc)
	{
		desc.SetGUID("{189A556E-B45C-4C9D-9B29-615FD75B6C76}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("magazinecomponent"));
		desc.SetLabel("Magazine");
		desc.SetDescription("The Weapon Magazine");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton });
		desc.AddMember(
				&magazine::size_
			,	'size'
			,	"size"
			,	"Size"
			,	"Size"
			,	magazine::PositiveInt{}
		);

		desc.AddMember(
				&magazine::capacity_
			,	'capa'
			,	"capacity"
			,	"Capacity"
			,	"Capacity"
			,	magazine::PositiveInt{}
		);
	}

	int32 magazine::remove(int32 amount)
	{
		const auto temp = size_.value > amount ? amount : size_.value;
		size_.value = std::clamp(size_.value - amount, 0, capacity_.value);

		update_player_hud();

		return temp;
	}

	void magazine::restore(int32 amount)
	{
		size_.value = std::clamp(size_.value + amount, 0, capacity_.value);

		if (DevelopmentTools::get_parent(*m_pEntity))
			update_player_hud();
	}

	void magazine::Initialize()
	{
		BoomerShooterEventSystem::instance().subscribe<PullTriggerEvent>(GetEntityId(), [this](const EventBase&)
		{
			is_active_ = true;
		});

		BoomerShooterEventSystem::instance().subscribe<ReleaseTriggerEvent>(GetEntityId(), [this](const EventBase&)
		{
			is_active_ = false;
		});
	}

	void magazine::OnShutDown()
	{
		BoomerShooterEventSystem::instance().unsubscribe<PullTriggerEvent>(GetEntityId());
		BoomerShooterEventSystem::instance().unsubscribe<ReleaseTriggerEvent>(GetEntityId());
	}

	void magazine::ProcessEvent(const SEntityEvent& event)
	{
#ifndef RELEASE
		if (gEnv->IsEditing())
			return;
#endif // !RELEASE

		switch (event.event) {
		case Cry::Entity::EEvent::AttachedToParent:
		{
			update_player_hud();
		}
		break;

		case Cry::Entity::EEvent::Update:
		{
			if (not is_active_)
				break;

			if (not is_automatic_)
				is_active_ = false;

			if (TimerManager::instance().is_timer_active(cooldown_timer_id_))
				break;

			TimerManager::instance().make_timer(cooldown_timer_id_, cooldown_time_, false, nullptr);
			remove(bullets_per_shot_);
		}
		break;

		}
	}

	Cry::Entity::EventFlags magazine::GetEventMask() const
	{
		return Cry::Entity::EEvent::AttachedToParent | Cry::Entity::EEvent::Update;
	}

	IEntityComponent::ComponentEventPriority magazine::GetEventPriority() const
	{
		return 13;
	}

	void magazine::update_player_hud()
	{
		tls::systems::boomer_shooter_ui_system_t::instance().call_ui_function<player_hud>(
				"update_current_ammo"
			,	size_.value
		);
	}
}	// namespace components