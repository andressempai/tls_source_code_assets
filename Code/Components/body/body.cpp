#include "body.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>

void register_body_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::body));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_body_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<body>& desc)
	{
		desc.SetGUID("{A7C684CE-3051-416D-9CFF-132C6313363D}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName{ "bodycomponent" });
		desc.SetLabel("Body Component");
		desc.SetDescription("Component for managing body parts");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
	}

#ifndef RELEASE
	void body::ProcessEvent(const SEntityEvent& event)
	{
		if (event.nParam[0] == 0)
			release_body();
	}

	Cry::Entity::EventFlags body::GetEventMask() const
	{
		return Cry::Entity::EEvent::Reset;
	}
#endif // !RELEASE
}	// namespace components