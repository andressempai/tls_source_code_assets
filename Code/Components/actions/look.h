#ifndef LOOK_H
#define LOOK_H

#include "Utils/shake_params.h"
#include "TimerManager.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CryAction/IActionMapManager.h>
#include <CryMath/Cry_Camera.h>
#include <CrySchematyc/MathTypes.h>

namespace tls::actions {
	class look final : public IEntityComponent, public IActionListener {
		using ClipPlane = Schematyc::Range<0, 32768>;
		using RotationAngle = CryTransform::CClampedAngle<>;
	
	public:
		friend void ReflectType(Schematyc::CTypeDesc<look>& desc);
	
		look() = default;
	
		template <typename data_t>
		look(data_t)
			:	near_plane_{ data_t::near_plane_ }
			,	far_plane_{ data_t::far_plane_ }
			,	min_pitch_rotation_{ RotationAngle::FromDegrees(data_t::min_pitch_rotation_) }
			,	max_pitch_rotation_{ RotationAngle::FromDegrees(data_t::max_pitch_rotation_) }
		{}
	
	private:
		void Initialize() override;
		void OnShutDown() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
		void OnAction(const ActionId& action, int activation_mode, float value) override;
	
		static constexpr auto rotation_speed = 0.002f;
	
		CCamera main_{};
		tls::utils::shake_params shake_params_{};
		Vec3 camera_location_{ ZERO };
		Vec2 mouse_location_delta_{ ZERO };
		TimerId shake_timer_id_{};
		ClipPlane near_plane_{};
		ClipPlane far_plane_{};
		RotationAngle min_pitch_rotation_{};
		RotationAngle max_pitch_rotation_{};
		f32 position_perlin_noise_coordinate_{};
		f32 rotation_perlin_noise_coordinate_{};
		f32 position_shake_noise_{};
		f32 rotation_shake_noise_{};
		bool is_shaking_{};
		bool is_dead_{};
	};
}	// namespace tls::actions

#endif // !LOOK_H