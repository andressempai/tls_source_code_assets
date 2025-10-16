#ifndef ENEMY_SYSTEM_H
#define ENEMY_SYSTEM_H

#include "Utils/ObjectPointer.h"

#include <array>
#include <utility>

struct IEntity;
struct SEntitySpawnParams;

namespace systems {
	class enemy_system {
		using entity_pair = std::pair<ObjectPointer<IEntity>, ObjectPointer<IEntity>>;
		using container_type = std::array<entity_pair, 50>;
		using iterator = container_type::iterator;

	public:
		static auto& instance()
		{
			static enemy_system system{};
			return system;
		}

		static auto make_entity_pair(ObjectPointer<IEntity> parent, ObjectPointer<IEntity> child) -> entity_pair;
		auto initialize(std::size_t size) -> void;
		auto create_enemy(SEntitySpawnParams& params) -> entity_pair;
		auto recycle(const entity_pair& entity_pair) -> void;

	private:
		enemy_system() = default;
		enemy_system(const enemy_system&) = delete;
		enemy_system(enemy_system&&) = delete;
		enemy_system& operator=(const enemy_system&) = delete;
		enemy_system& operator=(enemy_system&&) = delete;
		~enemy_system() = default;

		container_type character_instances_{};
		iterator next_avaible_position_{ character_instances_.begin() };
	};
} // namespace systems

#endif // !ENEMY_SYSTEM_H