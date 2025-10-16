#ifndef BODY_PART_H
#define BODY_PART_H

#include "Utils/health_pack.h"
#include "Utils/armor.h"
#include "EventSystem.h"

#include <CryAnimation/ICryMannequin.h>

#include <string_view>
#include <optional>
#include <tuple>
#include <type_traits>

using namespace std::string_view_literals;

namespace tls::utils {
	template <typename data_t, typename... child_t>
	class body_part {
	public:
		using armor_slot = std::optional<tls::utils::armor>;

		static constexpr auto children_count = sizeof...(child_t);

		template <typename base_body_t>
		void impact_damage(
				IEntity& entity
			,	IEntity& damage_causer_entity
			,	Vec3 impact_point
			,	Vec3 impact_direction
			,	int32 part_id
			,	int32 damage
			,	base_body_t& base_body
		)
		{
			const auto character = entity.GetCharacter(0);
			const string part_name = character->GetIDefaultSkeleton().GetJointNameByID(part_id);
		
			if (strcmp(name_.data(), part_name.c_str()) == 0) {
				auto damage_to_apply = [&]()
				{
					if (armor_)
						return armor_->harm(damage);

					return damage;
				}();
			
				health_pack_.harm(damage_to_apply);

				if constexpr (name_ != base_body_t::name_)
					base_body.health_pack_.harm(damage_to_apply);
			
				auto& event_system = BoomerShooterEventSystem::instance();
				if ((health_pack_.is_empty() and vital_) or base_body.health_pack_.is_empty()) {
					event_system.send(
							entity.GetId()
						,	DeadEvent{ impact_point, impact_direction, entity, damage_causer_entity, part_id }
					);
					return;
				}

				event_system.send(entity.GetId(), DamageReactionEvent{});

				if (armor_ and armor_->is_broken())
					armor_.reset();

				return;
			}

			apply_point_damage_to_each_child(
					std::make_index_sequence<children_count>{}
				,	entity
				,	damage_causer_entity
				,	impact_point
				,	impact_direction
				,	part_id, damage
				,	base_body
			);
		}

		void explosion_damage(IEntity& entity, IEntity& damage_causer_entity, Vec3 origin, Vec3 direction, int32 damage)
		{
			auto damage_to_apply = [&]()
			{
				if (armor_)
					return armor_->harm(damage);

				return damage;
			}();

			health_pack_.harm(damage_to_apply);

			if (health_pack_.is_empty()) {
				auto& event_system = BoomerShooterEventSystem::instance();
				event_system.send(entity.GetId(), DeadEvent{ origin, direction, entity, damage_causer_entity, -1 });
				return;
			}

			if (armor_ and armor_->is_broken())
				armor_.reset();
		}

		bool heal(const tls::utils::health_pack& health_pack)
		{
			if (not health_pack_.is_full()) {
				health_pack_.fill(health_pack);
				return true;
			}

			return false;
		}

		bool repair_armor(tls::utils::armor armor)
		{
			if (armor_) {
				if (not armor_->is_in_good_condition()) {
					armor_->repair(armor);
					return true;
				}
			}
			else {
				armor_ = armor;
				return true;
			}

			return false;
		}

		template <std::size_t... indexes_v, typename base_body_t>
		void apply_point_damage_to_each_child(
				std::index_sequence<indexes_v...>
			,	IEntity& entity
			,	IEntity& damage_causer_entity
			,	Vec3 impact_point
			,	Vec3 impact_direction
			,	int part_id
			,	int damage
			,	base_body_t& base_body
		)
		{
			if constexpr (not std::is_same_v<decltype(children_), void*>)
				(std::get<indexes_v>(children_).template impact_damage(
						entity
					,	damage_causer_entity
					,	impact_point
					,	impact_direction
					,	part_id
					,	damage
					,	base_body
				), ...);
		}

		std::conditional_t<(children_count > 0), std::tuple<child_t...>, void*> children_{};

		static constexpr std::string_view name_{ data_t::name_ };

		armor_slot armor_{ data_t::armor_ };
		tls::utils::health_pack health_pack_{ data_t::health_pack_ };
		bool vital_{ data_t::is_vital_ };
	};
}	// namespace tls::utils

constexpr auto without_armor = std::nullopt;

struct PlayerSpineBodyData {
	static constexpr auto name_ = "spine"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::extra_large_health_pack;
	static constexpr auto is_vital_ = true;
};

struct ZombieHeadBodyData {
	static constexpr auto name_ = "head"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::small_health_pack;
	static constexpr auto is_vital_ = true;
};

struct ZombieNeckBodyData {
	static constexpr auto name_ = "neck"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::small_health_pack;
	static constexpr auto is_vital_ = true;
};

struct ZombieTorsoBodyData {
	static constexpr auto name_ = "spine_02"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::large_health_pack;
	static constexpr auto is_vital_ = true;
};

struct ZombiePelvisBodyData {
	static constexpr auto name_ = "pelvis"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::large_health_pack;
	static constexpr auto is_vital_ = true;
};

struct ZombieLHipBodyData {
	static constexpr auto name_ = "l_hip"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieLKneeBodyData {
	static constexpr auto name_ = "l_knee"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieLAnkleBodyData {
	static constexpr auto name_ = "l_ankle"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieRHipBodyData {
	static constexpr auto name_ = "r_hip"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieRKneeBodyData {
	static constexpr auto name_ = "r_knee"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieRAnkleBodyData {
	static constexpr auto name_ = "r_ankle"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieLForeArmBodyData {
	static constexpr auto name_ = "l_forearm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieLArmBodyData {
	static constexpr auto name_ = "l_arm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieLWristBodyData {
	static constexpr auto name_ = "l_wrist"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieRForeArmBodyData {
	static constexpr auto name_ = "r_forearm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieRArmBodyData {
	static constexpr auto name_ = "r_arm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct ZombieRWristBodyData {
	static constexpr auto name_ = "r_wrist"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct PerderosLowerJawBodyData {
	static constexpr auto name_ = "lower_jaw_01"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct PerderosLJawBodyData {
	static constexpr auto name_ = "l_jaw_01"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct PerderosRJawBodyData {
	static constexpr auto name_ = "r_jaw_01"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct PerderosTorsoBodyData {
	static constexpr auto name_ = "spine_02"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::ultra_large_health_pack;
	static constexpr auto is_vital_ = true;
};

struct PerderosPelvisBodyData {
	static constexpr auto name_ = "pelvis"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::ultra_large_health_pack;
	static constexpr auto is_vital_ = true;
};

struct satyr_head_body_data {
	static constexpr auto name_ = "head"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::large_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_neck_body_data {
	static constexpr auto name_ = "neck"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::large_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_torso_body_data {
	static constexpr auto name_ = "spine_02"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::extra_large_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_l_forearm_body_data {
	static constexpr auto name_ = "l_forearm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::large_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_l_arm_body_data {
	static constexpr auto name_ = "l_arm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::large_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_l_wrist_body_data {
	static constexpr auto name_ = "l_arm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_r_forearm_body_data {
	static constexpr auto name_ = "r_forearm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::large_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_r_arm_body_data {
	static constexpr auto name_ = "r_arm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::large_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_r_wrist_body_data {
	static constexpr auto name_ = "r_arm"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_pelvis_body_data {
	static constexpr auto name_ = "pelvis"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::extra_large_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_l_hip_body_data {
	static constexpr auto name_ = "l_hip"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_l_knee_body_data {
	static constexpr auto name_ = "l_knee"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_l_ankle_body_data {
	static constexpr auto name_ = "l_ankle"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::small_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_l_ball_body_data {
	static constexpr auto name_ = "l_ball"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::small_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_r_hip_body_data {
	static constexpr auto name_ = "r_hip"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_r_knee_body_data {
	static constexpr auto name_ = "r_knee"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::medium_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_r_ankle_body_data {
	static constexpr auto name_ = "r_ankle"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::small_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_r_ball_body_data {
	static constexpr auto name_ = "r_ball"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::small_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_tail_01_body_data {
	static constexpr auto name_ = "tail_01"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::small_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_tail_02_body_data {
	static constexpr auto name_ = "tail_04"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::small_health_pack;
	static constexpr auto is_vital_ = false;
};

struct satyr_tail_03_body_data {
	static constexpr auto name_ = "tail_07"sv;
	static constexpr auto armor_ = without_armor;
	static constexpr auto health_pack_ = tls::utils::small_health_pack;
	static constexpr auto is_vital_ = false;
};

using player_spine = tls::utils::body_part<PlayerSpineBodyData>;

using zombie_head = tls::utils::body_part<ZombieHeadBodyData>;
using zombie_neck = tls::utils::body_part<ZombieNeckBodyData, zombie_head>;
using zombie_l_wrist = tls::utils::body_part<ZombieLWristBodyData>;
using zombie_l_arm = tls::utils::body_part<ZombieLArmBodyData, zombie_l_wrist>;
using zombie_l_forearm = tls::utils::body_part<ZombieLForeArmBodyData, zombie_l_arm>;
using zombie_r_wrist = tls::utils::body_part<ZombieRWristBodyData>;
using zombie_r_arm = tls::utils::body_part<ZombieRArmBodyData, zombie_r_wrist>;
using zombie_r_forearm = tls::utils::body_part<ZombieRForeArmBodyData, zombie_r_arm>;
using zombie_torso = tls::utils::body_part<ZombieTorsoBodyData, zombie_neck, zombie_l_forearm, zombie_r_forearm>;
using zombie_l_ankle = tls::utils::body_part<ZombieLAnkleBodyData>;
using zombie_l_knee = tls::utils::body_part<ZombieLKneeBodyData, zombie_l_ankle>;
using zombie_l_hip = tls::utils::body_part<ZombieLHipBodyData, zombie_l_knee>;
using zombie_r_ankle = tls::utils::body_part<ZombieRAnkleBodyData>;
using zombie_r_knee = tls::utils::body_part<ZombieRKneeBodyData, zombie_r_ankle>;
using zombie_r_hip = tls::utils::body_part<ZombieRHipBodyData, zombie_r_knee>;
using zombie_pelvis = tls::utils::body_part<ZombiePelvisBodyData, zombie_torso, zombie_l_hip, zombie_r_hip>;

using perderos_lower_jaw = tls::utils::body_part<PerderosLowerJawBodyData>;
using perderos_l_jaw = tls::utils::body_part<PerderosLJawBodyData>;
using perderos_r_jaw = tls::utils::body_part<PerderosRJawBodyData>;
using perderos_torso = tls::utils::body_part<PerderosTorsoBodyData, perderos_lower_jaw, perderos_l_jaw, perderos_r_jaw, zombie_l_forearm, zombie_r_forearm>;
using perderos_pelvis = tls::utils::body_part<PerderosPelvisBodyData, perderos_torso, zombie_l_hip, zombie_r_hip>;

using satyr_head = tls::utils::body_part<satyr_head_body_data>;
using satyr_neck = tls::utils::body_part<satyr_neck_body_data, satyr_head>;
using satyr_l_wrist = tls::utils::body_part<satyr_l_wrist_body_data>;
using satyr_l_arm = tls::utils::body_part<satyr_l_arm_body_data, satyr_l_wrist>;
using satyr_l_forearm = tls::utils::body_part<satyr_l_forearm_body_data, satyr_l_arm>;
using satyr_r_wrist = tls::utils::body_part<satyr_r_wrist_body_data>;
using satyr_r_arm = tls::utils::body_part<satyr_r_arm_body_data, satyr_r_wrist>;
using satyr_r_forearm = tls::utils::body_part<satyr_r_forearm_body_data, satyr_r_arm>;
using satyr_torso = tls::utils::body_part<satyr_torso_body_data, satyr_neck, satyr_l_forearm, satyr_r_forearm>;
using satyr_l_ball = tls::utils::body_part<satyr_l_ball_body_data>;
using satyr_l_ankle = tls::utils::body_part<satyr_l_ankle_body_data, satyr_l_ball>;
using satyr_l_knee = tls::utils::body_part<satyr_l_knee_body_data, satyr_l_ankle>;
using satyr_l_hip = tls::utils::body_part<satyr_l_hip_body_data, satyr_l_knee>;
using satyr_r_ball = tls::utils::body_part<satyr_r_ball_body_data>;
using satyr_r_ankle = tls::utils::body_part<satyr_r_ankle_body_data, satyr_r_ball>;
using satyr_r_knee = tls::utils::body_part<satyr_r_knee_body_data, satyr_r_ankle>;
using satyr_r_hip = tls::utils::body_part<satyr_r_hip_body_data, satyr_r_knee>;
using satyr_pelvis = tls::utils::body_part<satyr_pelvis_body_data, satyr_torso, satyr_l_hip, satyr_r_hip>;

#endif // !BODY_PART_H