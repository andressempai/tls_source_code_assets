#include "ai_listener.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>
#include <CryAISystem/IAISystem.h>
#include <CryAISystem/IFactionMap.h>

void register_ai_listener(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::ai_listener));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_ai_listener);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<ai_listener>& desc)
	{
		desc.SetGUID("{64F6D85C-6870-491A-B38D-98B6D8DC266C}"_cry_guid);
		desc.SetEditorCategory("AI Components");
		desc.SetName(Schematyc::CTypeName("ailistener"));
		desc.SetLabel("AI Listener");
		desc.SetDescription("Allow Entity to listen Other Entities.");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
	}

	void ai_listener::Initialize()
	{
		params_.listeningDistanceScale = 1.0f;
		params_.factionsToListenMask = 7;
		params_.onSoundHeardCallback = functor(*this, &ai_listener::on_heard_sound);
		params_.ears.push_back(Perception::SListenerEarParams{ GetWorldTransformMatrix().GetColumn3() });

		gEnv->pAISystem->GetAuditionMap()->RegisterListener(GetEntityId(), params_);
	}

	void ai_listener::ProcessEvent(const SEntityEvent& event)
	{
#ifndef RELEASE
		if (gEnv->IsEditing())
			return;
#endif // !RELEASE
	
		params_.ears[0] = Perception::SListenerEarParams{ GetWorldTransformMatrix().GetColumn3() };

		gEnv->pAISystem->GetAuditionMap()->ListenerChanged(
				GetEntityId()
			,	params_
			,	Perception::ListenerParamsChangeOptions::ChangedAll
		);
	}

	Cry::Entity::EventFlags ai_listener::GetEventMask() const
	{
		return Cry::Entity::EEvent::Update;
	}

	void ai_listener::on_heard_sound(const Perception::SSoundStimulusParams& stimulus)
	{
		const auto loud_entity = DevelopmentTools::search_entity_by_id(stimulus.sourceEntityId);

#ifndef RELEASE
		CryWarning(VALIDATOR_MODULE_3DENGINE, VALIDATOR_WARNING, "Loud Entity is: %s", loud_entity->GetName());
#endif // !RELEASE
	}
}	// namespace components