#ifndef AMMO_CRATE_H
#define AMMO_CRATE_H

#include "Utils/audio_trigger_params.h"
#include "Utils/light_params.h"
#include "TimerManager.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/MathTypes.h>

namespace components {
	class ammo_crate final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<ammo_crate>& desc);
	
		void respawn_immediately();
	
	private:
		void Initialize() override;
		void OnShutDown() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;

		Matrix34 initial_transform_{ IDENTITY };
		tls::utils::light_params light_params_{};
		tls::utils::audio_trigger_params collect_sound_{};
		TimerId respawn_timer_id_{};
		Schematyc::PositiveFloat respawn_time_{ 60.0f };
		bool was_collected_{};
	};
}	// namespace components
#endif // !AMMO_CRATE_H