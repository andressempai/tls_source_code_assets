#ifndef WEAPON_BOX_H
#define WEAPON_BOX_H

#include <string_view>
#include <utility>

using EntityId = unsigned int;

namespace tls::utils {
	template <typename tag_t>
	class weapon_box {
	public:
		weapon_box() : weapon_box("", INVALID_ENTITYID) {}
		weapon_box(std::string_view thumbnail, EntityId weapon_id)
			:	thumbnail_{ std::move(thumbnail) }
			,	weapon_id_{ std::move(weapon_id) }
		{}

		auto weapon_id() const -> EntityId
		{
			return weapon_id_;
		}

	private:
		std::string_view thumbnail_;
		EntityId weapon_id_;
	};
}	//	namespace tls::utils

#endif // !WEAPON_BOX_H