#ifndef SHOOT_H
#define SHOOT_H

#include <CryEntitySystem/IEntityComponent.h>
#include <CryAction/IActionMapManager.h>

namespace tls::actions {
	class shoot final : public IEntityComponent, public IActionListener {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<shoot>& desc);
	
	private:
		void Initialize() override;
		void OnShutDown() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
		void OnAction(const ActionId& action, int activation_mode, float value) override;
	
		EntityId weapon_id_{ INVALID_ENTITYID };
		bool is_switching_weapon_{};
	};
}	// namespace tls::actions

#endif // !SHOOT_H