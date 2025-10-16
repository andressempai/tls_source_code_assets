#ifndef SHOTGUN_H
#define SHOTGUN_H

#include "Utils/Tags.h"
#include "Utils/ammo_icon_type.h"
#include "Datas/WeaponsData.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class shotgun final : public IEntityComponent {
	public:
		using Tag = Tags::shotgun;
		using Data = Data::shotgun;

		static constexpr auto ammo_icon = tls::utils::ammo_icon_type::shotgun;

		friend void ReflectType(Schematyc::CTypeDesc<shotgun>& desc);

	private:
		void Initialize() override;
	};
}	// namespace components

#endif // !SHOTGUN_H