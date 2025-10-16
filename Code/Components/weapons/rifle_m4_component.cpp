#include "rifle_m4_component.h"
#include "Components/skeletal_mesh/skeletal_mesh.h"
#include "Components/animation/animation.h"
#include "Components/muzzle/muzzle.h"
#include "Components/magazine/magazine.h"
#include "user_code/animation_user_code/gun.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_rifle_m4_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::rifle_m4_component));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_rifle_m4_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<rifle_m4_component>& desc)
	{
		desc.SetGUID("{D7FB6AB0-C258-4821-8929-4885A567F49B}"_cry_guid);
		desc.SetEditorCategory("Weapons");
		desc.SetName(Schematyc::CTypeName{ "riflem4component" });
		desc.SetLabel("Rifle M4");
		desc.SetDescription("Use to represent a Rifle M4 inside world");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::HiddenFromUser });
	}

	void rifle_m4_component::Initialize()
	{
		const auto skeletal_mesh = DevelopmentTools::create_component_to_entity<components::skeletal_mesh>(*m_pEntity);
		const auto animation = DevelopmentTools::create_component_to_entity<components::animation>(*m_pEntity);
		const auto muzzle = DevelopmentTools::create_component_to_entity<components::muzzle>(*m_pEntity);
		const auto magazine = DevelopmentTools::create_component_to_entity<components::magazine>(*m_pEntity);

		skeletal_mesh->reset_with<rifle_m4_component::Data>();
		animation->reset_with<rifle_m4_component::Data>(user_code::animation::gun{ rifle_m4_component::Data{} });
		muzzle->reset_with<rifle_m4_component::Data>();
		magazine->reset_with<rifle_m4_component::Data>();
	}
}	// namespace components