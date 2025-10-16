#ifndef DOUBLE_BARREL_SHOTGUN_H
#define DOUBLE_BARREL_SHOTGUN_H

#include "Utils/Tags.h"
#include "Utils/ammo_icon_type.h"
#include "Datas/WeaponsData.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class double_barrel_shotgun final : public IEntityComponent {
	public:
		using Tag = Tags::double_barrel_shotgun;
		using Data = Data::double_barrel_shotgun;

		static constexpr auto ammo_icon = tls::utils::ammo_icon_type::shotgun;

		friend void ReflectType(Schematyc::CTypeDesc<double_barrel_shotgun>& desc);

	private:
		void Initialize() override;
	};
}	// namespace components

#endif // !DOUBLE_BARREL_SHOTGUN_H