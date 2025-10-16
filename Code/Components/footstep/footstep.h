#ifndef FOOTSTEP_H
#define FOOTSTEP_H

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class footstep final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<footstep>& desc);

	private:
		Cry::Entity::EventFlags GetEventMask() const override;
		void ProcessEvent(const SEntityEvent& event) override;
	};
}	// namespace components

#endif // !FOOTSTEP_H