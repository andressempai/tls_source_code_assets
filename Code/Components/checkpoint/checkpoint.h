#ifndef CHECKPOINT_H
#define CHECKPOINT_H

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class checkpoint final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<checkpoint>& desc);
	
	private:
		Cry::Entity::EventFlags GetEventMask() const override;
		void ProcessEvent(const SEntityEvent& event) override;
	};
}	// namespace components

#endif // !CHECKPOINT_H