#ifndef SLOTMAP_KEY_H
#define SLOTMAP_KEY_H

#include "type_alias.h"

constexpr auto invalid_generation = std::numeric_limits<tls::types::generation_type>::max();

struct [[nodiscard]] slotmap_key {
	tls::types::index_type index_{};
	tls::types::generation_type generation_{ invalid_generation };
};

inline auto make_slotmap_key(tls::types::index_type index, tls::types::generation_type generation)
{
	return slotmap_key{ index, generation };
}

#endif // !SLOTMAP_KEY_H