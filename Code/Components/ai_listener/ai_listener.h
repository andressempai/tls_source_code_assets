#ifndef AI_LISTENER_H
#define AI_LISTENER_H

#include <CryEntitySystem/IEntityComponent.h>
#include <CryPhysics/physinterface.h>
#include <CryAISystem/IAuditionMap.h>

namespace components {
	class ai_listener final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<ai_listener>& desc);
	
	private:
		void Initialize() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
	
		void on_heard_sound(const Perception::SSoundStimulusParams& stimulus);
	
		Perception::SListenerParams params_{};
	};
}	// namespace components

#endif // !AI_LISTENER_H