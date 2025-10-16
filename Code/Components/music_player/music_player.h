#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H

#include "Utils/audio_trigger_params.h"
#include "Utils/ObjectPointer.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/MathTypes.h>

namespace tls::utils {
	enum class volume_update_flag : unsigned char;
}

namespace components {
	class music_player_component final : public IEntityComponent {
		using volume_update_speed = Schematyc::Range<0, 2>;

	public:
		friend void ReflectType(Schematyc::CTypeDesc<music_player_component>& desc);

	private:
		void Initialize() override;
		void OnShutDown() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;

		tls::utils::audio_trigger_params music_to_play_{};
		ObjectPointer<IEntityAudioComponent> audio_component_{};
		volume_update_speed volume_update_speed_{ 1.0f };
		CryAudio::AuxObjectId audio_aux_object_id_{ CryAudio::DefaultAuxObjectId };

#ifndef RELEASE
		CryAudio::ControlId current_music_to_play_id_{ CryAudio::InvalidControlId };
#endif // !RELEASE

		f32 volume_multiplier_{ 1.0f };
		tls::utils::volume_update_flag volume_update_flag_{};
	};
}	// namespace components
#endif // !MUSIC_PLAYER_H