#ifndef STORE_TO_MAGAZINE_H
#define STORE_TO_MAGAZINE_H

#include "Utils/audio_trigger_params.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	struct store_to_magazine final : public IEntityComponent {
		store_to_magazine() = default;

		template <typename data_t>
		store_to_magazine(data_t) : audio_trigger_params_{ data_t::collected_audio_trigger_name_.data() }
		{
			audio_trigger_params_.audio_id_ = CryAudio::StringToId(audio_trigger_params_.collected_audio_trigger_name_.c_str());
		}

		friend void ReflectType(Schematyc::CTypeDesc<store_to_magazine>& desc);

		void Initialize() override;

		tls::utils::audio_trigger_params audio_trigger_params_{};
	};
}	// namespace components

#endif // !STORE_TO_MAGAZINE_H