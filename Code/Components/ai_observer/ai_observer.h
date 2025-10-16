#ifndef AI_OBSERVER_H
#define AI_OBSERVER_H

#include <CryEntitySystem/IEntityComponent.h>
#include <CryAISystem/IVisionMap.h>

namespace components {
	class ai_observer final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<ai_observer>& desc);
	
	private:
		void Initialize() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
	
		void visibility_status_change(
				const VisionID& observer_id
			,	const ObserverParams& observer_params
			,	const VisionID& observable_id
			,	const ObservableParams& observable_params
			,	bool is_visible
		);
	
		ObserverParams params_{};
		ObserverID id_{};
	};
}	// namespace components

#endif // !AI_OBSERVER_H