#include "behavior_tree.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_behavior_tree_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::behavior_tree));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_behavior_tree_component);
	
namespace components {
	void ReflectType(Schematyc::CTypeDesc<behavior_tree>& desc)
	{
		desc.SetGUID("{61AA1668-BA59-4607-8DDB-7D9DE1917BFD}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("behaviortreecomponent"));
		desc.SetLabel("Behavior Tree");
		desc.SetDescription("Allow Entity to use any Behavior Tree");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
	}
	
	void behavior_tree::stop_behavior_tree()
	{
		DevelopmentTools::stop_behavior_tree_in_entity(*m_pEntity);
	}
	
	void behavior_tree::OnShutDown()
	{
		stop_behavior_tree();
	}

#ifndef RELEASE
	void behavior_tree::ProcessEvent(const SEntityEvent& event)
	{
		if (event.nParam[0] == 0)
			stop_behavior_tree();
	}

	Cry::Entity::EventFlags behavior_tree::GetEventMask() const
	{
		return Cry::Entity::EEvent::Reset;
	}
#endif // !RELEASE
}	// namespace components