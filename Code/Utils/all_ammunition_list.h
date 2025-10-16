#ifndef ALL_AMMUNITION_LIST_H
#define ALL_AMMUNITION_LIST_H

#include "Types/ammunition_types.h"

namespace tls::utils {
	using all_ammunition_list = mp::type_list<components::pistol_ammunition, components::shotgun_ammunition>;
}	// namespace tls::utils

#endif // !ALL_AMMUNITION_LIST_H