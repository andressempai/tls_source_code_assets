#ifndef RIFLE_M4_H
#define RIFLE_M4_H

#include "Utils/Tags.h"
#include "Utils/ammo_icon_type.h"
#include "Datas/WeaponsData.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class rifle_m4_component final : public IEntityComponent {
	public:
		using Tag = Tags::rifle_m4;
		using Data = Data::rifle_m4;

		static constexpr auto ammo_icon = tls::utils::ammo_icon_type::pistol;

		friend void ReflectType(Schematyc::CTypeDesc<rifle_m4_component>& desc);

	private:
		void Initialize() override;
	};
}	// namespace components

#endif // !RIFLE_M4_H