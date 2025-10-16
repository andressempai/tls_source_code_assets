#ifndef ORIENT_H
#define ORIENT_H

#include <CryEntitySystem/IEntityComponent.h>

enum struct attack_state : uint8;

namespace components {
	class orient final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<orient>& desc);
	
		void reset();

	private:
		void Initialize() override;
		void OnShutDown() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
	
		attack_state attack_state_{};
		bool can_stop_transform_{};
	};
}	// namespace components

#endif // !ORIENT_H