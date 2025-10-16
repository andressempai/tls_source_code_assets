#ifndef AMMUNITION_TYPES_H
#define AMMUNITION_TYPES_H

#include "Components/DVEntity.h"
#include "Components/dynamic_mesh/dynamic_mesh.h"
#include "Components/magazine/magazine.h"
#include "Components/store_to_magazine/store_to_magazine.h"
#include "Datas/AmmunitionsData.h"
#include "Datas/ComponentsData.h"
#include "Utils/Tags.h"

namespace components {
	using pistol_ammunition = DVEntity<
			Tags::Pistol
		,	mp::type_list<>
		,	mp::type_list<>
		,	mp::type_list<dynamic_mesh, magazine, store_to_magazine>
		,	data::pistol_ammunition
		,	ComponentData::PistolAmmunition
	>;
	
	using shotgun_ammunition = DVEntity<
			Tags::shotgun
		,	mp::type_list<>
		,	mp::type_list<>
		,	mp::type_list<dynamic_mesh, magazine, store_to_magazine>
		,	data::shotgun_ammunition
		,	ComponentData::ShotgunAmmunition
	>;
}	// namespace components

#endif // !AMMUNITION_TYPES_H