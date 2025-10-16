#include "pistol_component.h"
#include "Components/skeletal_mesh/skeletal_mesh.h"
#include "Components/animation/animation.h"
#include "Components/muzzle/muzzle.h"
#include "Components/magazine/magazine.h"
#include "user_code/animation_user_code/gun.h"
#include "Utils/meta_programming.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_pistol_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::pistol_component));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_pistol_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<pistol_component>& desc)
	{
		desc.SetGUID("{43BDACDF-8DFD-4EA2-A259-A955301F1B11}"_cry_guid);
		desc.SetEditorCategory("Weapons");
		desc.SetName(Schematyc::CTypeName{ "pistolcomponent" });
		desc.SetLabel("Pistol");
		desc.SetDescription("Pistol");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::HiddenFromUser });
	}

	void pistol_component::Initialize()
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