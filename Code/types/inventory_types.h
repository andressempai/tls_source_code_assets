#ifndef INVENTORY_TYPES_H
#define INVENTORY_TYPES_H

#include "Components/inventory/inventory.h"
#include "weapon_box_types.h"
#include "Datas/ComponentsData.h"

namespace components {
	using weapon_inventory = inventory<
			ComponentData::WeaponInventory
		,	tls::utils::pistol_weapon_box
		,	tls::utils::shotgun_weapon_box
		,	tls::utils::rifle_m4_weapon_box
		,	tls::utils::double_barrel_shotgun_box
	>;
}	// namespace components

#endif // !INVENTORY_TYPES_H