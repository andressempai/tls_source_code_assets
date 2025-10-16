#include "shotgun_component.h"
#include "Components/skeletal_mesh/skeletal_mesh.h"
#include "Components/animation/animation.h"
#include "Components/muzzle/muzzle.h"
#include "Components/magazine/magazine.h"
#include "user_code/animation_user_code/gun.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_shotgun_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::shotgun));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_shotgun_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<shotgun>& desc)
	{
		desc.SetGUID("{23F79A2E-B882-44C8-9582-A0926A55A1B6}"_cry_guid);
		desc.SetEditorCategory("Weapons");
		desc.SetName(Schematyc::CTypeName{ "shotguncomponent" });
		desc.SetLabel("Shotgun");
		desc.SetDescription("Use to represent a Shotgun inside world");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::HiddenFromUser });
	}

	void shotgun::Initialize()
	{
		const auto skeletal_mesh = DevelopmentTools::create_component_to_entity<components::skeletal_mesh>(*m_pEntity);
		const auto animation = DevelopmentTools::create_component_to_entity<components::animation>(*m_pEntity);
		const auto muzzle = DevelopmentTools::create_component_to_entity<components::muzzle>(*m_pEntity);
		const auto magazine = DevelopmentTools::create_component_to_entity<components::magazine>(*m_pEntity);

		skeletal_mesh->reset_with<Data>();
		animation->reset_with<Data>(user_code::animation::gun{ Data{} });
		muzzle->reset_with<Data>();
		magazine->reset_with<Data>();
	}
}	// namespace components