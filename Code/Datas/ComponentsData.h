#ifndef COMPONENTS_DATA_H
#define COMPONENTS_DATA_H

#include <CryExtension/CryGUID.h>

#include <string_view>

using namespace std::string_view_literals;

constexpr auto character_category = "Characters"sv;
constexpr auto game_components_category = "Game Components"sv;
constexpr auto stage_elements_category = "Stage Elements"sv;

namespace ComponentData {
	struct player_entity_mesh {
		static constexpr auto guid = "{73ADC1B7-9AEF-411D-BA5E-4F0457EDB154}"_cry_guid;
		static constexpr auto category = character_category;
		static constexpr auto name = "playerentitymeshcomponent"sv;
		static constexpr auto label = "Player Entity Mesh"sv;
		static constexpr auto description = "Player Entity Mesh"sv;
	};

	struct player_entity_physics {
		static constexpr auto guid = "{799E034A-C31A-47F6-866D-4072B9D920DC}"_cry_guid;
		static constexpr auto category = character_category;
		static constexpr auto name = "playermeshphysiccomponent"sv;
		static constexpr auto label = "Player Entity Physic"sv;
		static constexpr auto description = "Player Entity Physic"sv;
	};

	struct PistolAmmunition {
		static constexpr auto guid = "{37A35A55-4EAD-4D43-A67A-13AD2E8BDC39}"_cry_guid;
		static constexpr auto category = stage_elements_category;
		static constexpr auto name = "pistolammunitioncomponent"sv;
		static constexpr auto label = "Pistol Ammunition"sv;
		static constexpr auto description = "Pistol Ammunition inside world."sv;
	};

	struct ShotgunAmmunition {
		static constexpr auto guid = "{8EF75C96-0B98-42C4-A03E-971076C08CDB}"_cry_guid;
		static constexpr auto category = stage_elements_category;
		static constexpr auto name = "shotgunammunitioncomponent"sv;
		static constexpr auto label = "Shotgun Ammunition"sv;
		static constexpr auto description = "Shotgun Ammunition inside world"sv;
	};

	struct AmmunitionInventory {
		static constexpr auto guid = "{86A9237E-4367-4DE2-8084-83F52349E550}"_cry_guid;
		static constexpr auto category = game_components_category;
		static constexpr auto name = "mainammunitioninventorycomponent"sv;
		static constexpr auto label = "Main Ammunition Inventory"sv;
		static constexpr auto description = "Use to represent the Ammunition Inventory for the Main Character."sv;
	};

	struct WeaponInventory {
		static constexpr auto guid = "{906A3D55-9CBF-45DB-A3FF-9B71786E681D}"_cry_guid;
		static constexpr auto category = game_components_category;
		static constexpr auto name = "mainweaponinventorycomponent"sv;
		static constexpr auto label = "Main Weapon Inventory"sv;
		static constexpr auto description = "Use to represent the Weapon Inventory for the Main Character."sv;
	};
}

#endif // !COMPONENTS_DATA_H