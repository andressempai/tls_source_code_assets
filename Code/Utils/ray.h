#ifndef RAY_H
#define RAY_H

#include <CryMath/Cry_Math.h>

namespace tls::utils {
	struct ray {
		Vec3 origin_{ ZERO };
		Vec3 direction_{ ZERO };
	};
}	// namespace tls::utils

#endif // !RAY_H