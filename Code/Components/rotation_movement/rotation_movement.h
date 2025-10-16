#ifndef ROTATION_MOVEMENT_H
#define ROTATION_MOVEMENT_H

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class rotation_movement : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<rotation_movement>& desc);

		rotation_movement();

	private:
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;

		Vec3 axis_;
		f32 speed_;
	};
}	// namespace components
#endif // !ROTATION_MOVEMENT_H