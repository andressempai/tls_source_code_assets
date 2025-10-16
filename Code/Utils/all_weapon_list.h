#ifndef ALL_WEAPON_LIST_H
#define ALL_WEAPON_LIST_H

#include "Components/weapons/pistol_component.h"
#include "Components/weapons/shotgun_component.h"
#include "Components/weapons/rifle_m4_component.h"
#include "Components/weapons/double_barrel_shotgun.h"
#include "meta_programming.h"

namespace tls::utils {
	using all_weapon_list = mp::type_list<
			components::pistol_component
		,	components::shotgun
		,	components::rifle_m4_component
		,	components::double_barrel_shotgun
	>;
}	// namespace tls::utils

#endif // !ALL_WEAPON_LIST_H