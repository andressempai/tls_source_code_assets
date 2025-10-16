#ifndef BODY_SYSTEM_H
#define BODY_SYSTEM_H

#include "Utils/body_part.h"
#include "Utils/meta_programming.h"

#include <variant>
#include <unordered_map>

namespace tls::systems {
	class body_system {
	public:
		using body_list = mp::type_list<player_spine, zombie_pelvis, perderos_pelvis, satyr_pelvis>;
		using any_body = mp::transform_to_type_list_like_t<body_list, std::variant>;

		static body_system& instance()
		{
			static body_system body_manager{};
			return body_manager;
		}

		template <typename body_t, typename = std::enable_if_t<mp::has_type_v<body_t, body_list>>>
		any_body& create_body(EntityId id)
		{
			const auto [iter, _] = bodies_.emplace(id, body_t{});
			return iter->second;
		}

		any_body& get_body(EntityId id)
		{
			return bodies_.at(id);
		}

		void remove_body(EntityId id)
		{
			bodies_.erase(id);
		}

	private:
		body_system() = default;
		body_system(const body_system&) = delete;
		body_system(body_system&&) = delete;

		body_system& operator=(const body_system&) = delete;
		body_system& operator=(body_system&&) = delete;

		~body_system() = default;

		std::unordered_map<EntityId, any_body> bodies_{};
	};
}	// namespace tls::sytems

#endif // !BODY_SYSTEM_H