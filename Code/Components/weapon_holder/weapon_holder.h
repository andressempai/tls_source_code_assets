#ifndef WEAPON_HOLDER_H
#define WEAPON_HOLDER_H

#include "Utils/ObjectPointer.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class weapon_holder final : public IEntityComponent {
	public:
		weapon_holder() = default;

		template <typename data_t>
		weapon_holder(data_t) {}

		friend struct find_attachment_send_equip_event_and_update_player_hud;
		friend void ReflectType(Schematyc::CTypeDesc<weapon_holder>& desc);

	private:
		Cry::Entity::EventFlags GetEventMask() const override;
		void ProcessEvent(const SEntityEvent& event) override;

		std::string_view equipped_weapon_grip_{};
		std::string_view animation_tag_{};
		ObjectPointer<IEntity> current_weapon_{};
	};
}	// namespace components

#endif // !WEAPON_HOLDER_H