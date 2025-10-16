#include "rotation_movement.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

constexpr auto default_rotation_speed = 45.0f;

void register_rotation_movement_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::rotation_movement));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_rotation_movement_component)

namespace components {
	void ReflectType(Schematyc::CTypeDesc<rotation_movement>& desc)
	{
		desc.SetGUID("{2FBB0878-01DD-4BCE-A815-6FF084C1164B}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName{ "rotationmovementcomponent" });
		desc.SetLabel("Rotation Movement");
		desc.SetDescription("Rotate Entity in a constant way");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
		desc.AddMember(
				&rotation_movement::axis_
			,	'axis'
			,	"Axis"
			,	"Axis"
			,	"Axis of rotation"
			,	DevelopmentTools::make_up_vector3()
		);
	
		desc.AddMember(
				&rotation_movement::speed_
			,	'spee'
			,	"Speed"
			,	"Speed"
			,	"Speed of rotation"
			,	default_rotation_speed
		);
	}
	
	rotation_movement::rotation_movement()
		:	axis_{ DevelopmentTools::make_up_vector3() }
		,	speed_{ default_rotation_speed }
	{}
	
	void rotation_movement::ProcessEvent(const SEntityEvent& event)
	{
#ifndef RELEASE
		if (gEnv->IsEditing())
			return;
#endif // !RELEASE
	
		const auto currentRotation = m_pEntity->GetRotation();
		const auto rotation_to_apply = Quat::CreateRotationZ(DEG2RAD(speed_) * event.fParam[0]);
		m_pEntity->SetRotation(currentRotation * rotation_to_apply);
	}
	
	Cry::Entity::EventFlags rotation_movement::GetEventMask() const
	{
		return Cry::Entity::EEvent::Update;
	}
}	// namespace components