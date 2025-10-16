#ifndef VOLUME_UPDATE_FLAGS
#define VOLUME_UPDATE_FLAGS

namespace tls::utils {
	enum class volume_update_flag : unsigned char {
			none
		,	increase
		,	reduce
	};
}

#endif // !VOLUME_UPDATE_FLAGS