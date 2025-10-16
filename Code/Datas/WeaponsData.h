#ifndef WEAPONS_DATA_H
#define WEAPONS_DATA_H

#include "DevelopmentTools.h"

using namespace std::string_view_literals;

namespace Data {
	struct Pistol {
		static constexpr auto character_file_path_ = "objects/characters/pistol/pistol.cdf"sv;
		static constexpr auto material_file_path_ = "objects/characters/pistol/pistol.mtl"sv;
		static constexpr auto can_cast_shadow_ = false;
		static constexpr auto controller_definition_file_path_ = "animations/mannequin/adb/male_arms_controller_definitions.xml"sv;
		static constexpr auto animation_data_base_file_path_ = "animations/mannequin/adb/pistol.adb"sv;
		static constexpr auto scope_contexts_ = DevelopmentTools::make_array("PistolContext"sv);
		static constexpr auto animation_drive_motion_ = false;
		static constexpr auto animation_tag_name_ = "Pistol"sv;

		static constexpr auto mesh_position_x_ = 0.0f;
		static constexpr auto mesh_position_y_ = 0.0f;
		static constexpr auto mesh_position_z_ = 0.0f;
		static constexpr auto mesh_rotation_angle_x_ = 0.0f;
		static constexpr auto mesh_rotation_angle_y_ = 0.0f;
		static constexpr auto mesh_rotation_angle_z_ = 0.0f;
		static constexpr auto mesh_scale_x_ = 1.0f;
		static constexpr auto mesh_scale_y_ = 1.0f;
		static constexpr auto mesh_scale_z_ = 1.0f;

		static constexpr auto grip_name_ = "pistol_attachment"sv;
		static constexpr auto collected_audio_trigger_name_ = ""sv;
		static constexpr auto thumbnail_ = ""sv;

		static constexpr auto mass_ = 1.0f;

		static constexpr auto pos_shake_frequency_ = 7.35f;
		static constexpr auto rot_shake_frequency_ = 5.55f;
		static constexpr auto pos_shake_amplitude_ = 0.255f;
		static constexpr auto rot_shake_amplitude_ = 0.015f;
		static constexpr auto shake_duration_ = 0.15f;

		static constexpr auto damage_ = 13;
		static constexpr auto magazine_size_ = 100;
		static constexpr auto magazine_capacity_ = magazine_size_;
		static constexpr auto bullets_per_shot_ = 1;
		static constexpr auto cooldown_time_ = 0.215f;
		static constexpr auto bullets_per_reload_ = magazine_capacity_;
		static constexpr auto reload_cooldown_ = 2.44f;
		static constexpr auto spread_ = 0.002f;
		static constexpr auto contact_impulse_ = 75.0f;
		static constexpr auto number_of_projectiles_ = 1;
		static constexpr auto max_distance_ = 100.0f;
		static constexpr auto is_automatic_ = false;
		static constexpr auto can_it_be_reloaded_in_loop_ = false;
	};

	struct shotgun {
		static constexpr auto character_file_path_ = "objects/characters/western_shotgun/western_shotgun.cdf"sv;
		static constexpr auto material_file_path_ = "objects/characters/western_shotgun/western_shotgun.mtl"sv;
		static constexpr auto can_cast_shadow_ = false;
		static constexpr auto animation_data_base_file_path_ = "animations/mannequin/adb/shotgun.adb"sv;
		static constexpr auto controller_definition_file_path_ = "animations/mannequin/adb/male_arms_controller_definitions.xml"sv;
		static constexpr auto scope_contexts_ = DevelopmentTools::make_array("ShotgunContext"sv);
		static constexpr auto animation_drive_motion_ = false;
		static constexpr auto animation_tag_name_ = "shotgun"sv;

		static constexpr auto mesh_position_x_ = 0.0f;
		static constexpr auto mesh_position_y_ = 0.0f;
		static constexpr auto mesh_position_z_ = 0.0f;
		static constexpr auto mesh_rotation_angle_x_ = 0.0f;
		static constexpr auto mesh_rotation_angle_y_ = 0.0f;
		static constexpr auto mesh_rotation_angle_z_ = 0.0f;
		static constexpr auto mesh_scale_x_ = 1.0f;
		static constexpr auto mesh_scale_y_ = 1.0f;
		static constexpr auto mesh_scale_z_ = 1.0f;

		static constexpr auto grip_name_ = "western_shotgun_attachment"sv;
		static constexpr auto collected_audio_trigger_name_ = ""sv;
		static constexpr auto thumbnail_ = ""sv;

		static constexpr auto mass_ = 2.4f;

		static constexpr auto pos_shake_frequency_ = 5.55f;
		static constexpr auto rot_shake_frequency_ = 18.0f;
		static constexpr auto pos_shake_amplitude_ = 0.45f;
		static constexpr auto rot_shake_amplitude_ = 0.04f;
		static constexpr auto shake_duration_ = 0.215f;

		static constexpr auto damage_ = 90;
		static constexpr auto magazine_size_ = 50;
		static constexpr auto magazine_capacity_ = magazine_size_;
		static constexpr auto bullets_per_shot_ = 1;
		static constexpr auto cooldown_time_ = 0.84f;
		static constexpr auto bullets_per_reload_ = 1;
		static constexpr auto reload_cooldown_ = 0.77f;
		static constexpr auto spread_ = 0.07f;
		static constexpr auto contact_impulse_ = 250.0f;
		static constexpr auto number_of_projectiles_ = 6;
		static constexpr auto max_distance_ = 100.0f;
		static constexpr auto is_automatic_ = false;
		static constexpr auto can_it_be_reloaded_in_loop_ = true;
	};

	struct rifle_m4 {
		static constexpr auto character_file_path_ = "objects/characters/rifle_m4/rifle_m4.cdf"sv;
		static constexpr auto material_file_path_ = "objects/characters/rifle_m4/rifle_m4.mtl"sv;
		static constexpr auto can_cast_shadow_ = false;
		static constexpr auto animation_data_base_file_path_ = "animations/mannequin/adb/rifle_m4.adb"sv;
		static constexpr auto controller_definition_file_path_ = "animations/mannequin/adb/male_arms_controller_definitions.xml"sv;
		static constexpr auto scope_contexts_ = DevelopmentTools::make_array("RifleM4Context"sv);
		static constexpr auto animation_drive_motion_ = false;
		static constexpr auto animation_tag_name_ = "RifleM4"sv;

		static constexpr auto mesh_position_x_ = 0.0f;
		static constexpr auto mesh_position_y_ = 0.0f;
		static constexpr auto mesh_position_z_ = 0.0f;
		static constexpr auto mesh_rotation_angle_x_ = 0.0f;
		static constexpr auto mesh_rotation_angle_y_ = 0.0f;
		static constexpr auto mesh_rotation_angle_z_ = 0.0f;
		static constexpr auto mesh_scale_x_ = 1.0f;
		static constexpr auto mesh_scale_y_ = 1.0f;
		static constexpr auto mesh_scale_z_ = 1.0f;

		static constexpr auto grip_name_ = "rifle_m4_attachment"sv;
		static constexpr auto collected_audio_trigger_name_ = ""sv;
		static constexpr auto thumbnail_ = ""sv;

		static constexpr auto mass_ = 2.1f;

		static constexpr auto pos_shake_frequency_ = 9.0f;
		static constexpr auto rot_shake_frequency_ = 15.0f;
		static constexpr auto pos_shake_amplitude_ = 0.21f;
		static constexpr auto rot_shake_amplitude_ = 0.03f;
		static constexpr auto shake_duration_ = 0.145f;

		static constexpr auto damage_ = 18;
		static constexpr auto magazine_size_ = 300;
		static constexpr auto magazine_capacity_ = magazine_size_;
		static constexpr auto bullets_per_shot_ = 1;
		static constexpr auto cooldown_time_ = 0.18f;
		static constexpr auto bullets_per_reload_ = magazine_capacity_;
		static constexpr auto reload_cooldown_ = 0.77f;
		static constexpr auto spread_ = 0.011f;
		static constexpr auto contact_impulse_ = 100.0f;
		static constexpr auto number_of_projectiles_ = 1;
		static constexpr auto max_distance_ = 100.0f;
		static constexpr auto is_automatic_ = true;
		static constexpr auto can_it_be_reloaded_in_loop_ = false;
	};

	struct double_barrel_shotgun {
		static constexpr auto character_file_path_ = "objects/characters/double_barrel_shotgun/double_barrel_shotgun.cdf"sv;
		static constexpr auto material_file_path_ = "objects/characters/double_barrel_shotgun/double_barrel_shotgun.mtl"sv;
		static constexpr auto can_cast_shadow_ = false;
		static constexpr auto animation_data_base_file_path_ = "animations/mannequin/adb/double_barrel_shotgun.adb"sv;
		static constexpr auto controller_definition_file_path_ = "animations/mannequin/adb/male_arms_controller_definitions.xml"sv;
		static constexpr auto scope_contexts_ = DevelopmentTools::make_array("DoubleBarrelShotgunContext"sv);
		static constexpr auto animation_drive_motion_ = false;
		static constexpr auto animation_tag_name_ = "DoubleBarrelShotgun"sv;

		static constexpr auto mesh_position_x_ = 0.0f;
		static constexpr auto mesh_position_y_ = 0.0f;
		static constexpr auto mesh_position_z_ = 0.0f;
		static constexpr auto mesh_rotation_angle_x_ = 0.0f;
		static constexpr auto mesh_rotation_angle_y_ = 0.0f;
		static constexpr auto mesh_rotation_angle_z_ = 0.0f;
		static constexpr auto mesh_scale_x_ = 1.0f;
		static constexpr auto mesh_scale_y_ = 1.0f;
		static constexpr auto mesh_scale_z_ = 1.0f;

		static constexpr auto grip_name_ = "double_barrel_shotgun_attachment"sv;
		static constexpr auto collected_audio_trigger_name_ = ""sv;
		static constexpr auto thumbnail_ = ""sv;

		static constexpr auto mass_ = 3.1f;

		static constexpr auto pos_shake_frequency_ = 7.55f;
		static constexpr auto rot_shake_frequency_ = 18.5f;
		static constexpr auto pos_shake_amplitude_ = 0.55f;
		static constexpr auto rot_shake_amplitude_ = 0.09f;
		static constexpr auto shake_duration_ = 0.215f;

		static constexpr auto damage_ = 180;
		static constexpr auto magazine_size_ = 36;
		static constexpr auto magazine_capacity_ = magazine_size_;
		static constexpr auto bullets_per_shot_ = 2;
		//static constexpr auto cooldown_time_ = 3.75f;
		static constexpr auto cooldown_time_ = 0.76f;
		static constexpr auto bullets_per_reload_ = 2;
		static constexpr auto reload_cooldown_ = 0.77f;
		static constexpr auto spread_ = 0.07f;
		static constexpr auto contact_impulse_ = 300.0f;
		static constexpr auto number_of_projectiles_ = 12;
		static constexpr auto max_distance_ = 100.0f;
		static constexpr auto is_automatic_ = false;
		static constexpr auto can_it_be_reloaded_in_loop_ = false;
	};
}

#endif // !WEAPONS_DATA_H