#ifndef FIREBALL_H
#define FIREBALL_H

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class fireball final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<fireball>& desc);

	private:
		void Initialize() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
	};
}	// namespace components
#endif // !FIREBALL_H