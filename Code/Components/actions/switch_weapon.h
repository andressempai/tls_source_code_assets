#ifndef SWITCH_WEAPON_H
#define SWITCH_WEAPON_H

#include "Utils/ObjectPointer.h"
#include "Types/inventory_types.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CryAction/IActionMapManager.h>

#include <bitset>

enum struct weapon_to_swich {
		next_gun
	,	previous_gun
	,	pistol
	,	shotgun
	,	rifle_m4
	,	double_barrel_shotgun
	,	all_types
};

namespace tls::actions {
	class switch_weapon final : public IEntityComponent, public IActionListener {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<switch_weapon>& desc);
	
		void switch_weapon_to(weapon_to_swich type);
	
	private:
		void Initialize() override;
		void OnShutDown() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
		void OnAction(const ActionId& action, int activation_mode, float value) override;
	
		ObjectPointer<components::weapon_inventory::ConstIterator> gun_iterator_{};
		std::bitset<static_cast<std::size_t>(weapon_to_swich::all_types)> input_actions_{};
		bool is_switching_weapon_{};
	};
}	// namespace tls::actions

#endif // !SWITCH_WEAPON_H