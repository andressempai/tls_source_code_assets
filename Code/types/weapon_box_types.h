#ifndef WEAPON_BOX_TYPES_H
#define WEAPON_BOX_TYPES_H

#include "Utils/weapon_box.h"
#include "Utils/Tags.h"

namespace tls::utils {
	using pistol_weapon_box = weapon_box<Tags::Pistol>;
	using shotgun_weapon_box = weapon_box<Tags::shotgun>;
	using rifle_m4_weapon_box = weapon_box<Tags::rifle_m4>;
	using double_barrel_shotgun_box = weapon_box<Tags::double_barrel_shotgun>;
}	// namespace components

#endif // !WEAPON_BOX_TYPES_H