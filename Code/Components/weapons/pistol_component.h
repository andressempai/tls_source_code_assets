#ifndef PISTOL_H
#define PISTOL_H

#include "Utils/Tags.h"
#include "Utils/ammo_icon_type.h"
#include "Datas/WeaponsData.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class pistol_component final : public IEntityComponent {
	public:
		using Tag = Tags::Pistol;
		using Data = Data::Pistol;

		static constexpr auto ammo_icon = tls::utils::ammo_icon_type::pistol;

		friend void ReflectType(Schematyc::CTypeDesc<pistol_component>& desc);

	private:
		void Initialize() override;
	};
}	// namespace components

#endif // !PISTOL_H