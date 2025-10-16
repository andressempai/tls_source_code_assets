#ifndef AI_OBSERVABLE_H
#define AI_OBSERVABLE_H

#include <CryEntitySystem/IEntityComponent.h>
#include <CryAISystem/IVisionMap.h>

namespace components {
	class ai_observable final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<ai_observable>& desc);

	private:
		void Initialize() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;

		ObservableParams params_{};
		ObservableID id_{};
	};
}	// namespace components

#endif // !AI_OBSERVABLE_H