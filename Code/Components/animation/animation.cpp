#include "animation.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>

void register_animation_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::animation));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_animation_component);
	
namespace components {
	void ReflectType(Schematyc::CTypeDesc<animation>& desc)
	{
		desc.SetGUID("{C324BDE6-F448-4FD6-A4CE-61F79EDB9307}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("animationecomponent"));
		desc.SetLabel("Animatione");
		desc.SetDescription("This component is used to animate entities.");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton });
	}
	
	void animation::OnShutDown()
	{
		if (animation_context_)
			DevelopmentTools::destroy_animation_context(animation_context_);

		if (action_controller_)
			DevelopmentTools::destroy_action_controller(action_controller_);
	}
	
	Cry::Entity::EventFlags animation::GetEventMask() const
	{
		return
				Cry::Entity::EEvent::Update 
			|	Cry::Entity::EEvent::AnimationEvent
#ifndef RELEASE
			|	Cry::Entity::EEvent::Reset
#endif // !RELEASE
			;
	}
	
	void animation::ProcessEvent(const SEntityEvent& event)
	{
#ifndef RELEASE
		if (gEnv->IsEditing())
			return;
#endif // !RELEASE

		switch (event.event) {
		case Cry::Entity::EEvent::Update:
		{
			if (action_controller_)
				action_controller_->Update(event.fParam[0]);
		}
		break;

#ifndef RELEASE
		case Cry::Entity::EEvent::Reset:
		{
			if (event.nParam[0] == 0)
				release_mannequin();
		}
		break;
#endif // !RELEASE
		}

		user_code_.process_event(event);
	}
} // namespace components