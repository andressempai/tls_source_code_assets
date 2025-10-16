#ifndef MUZZLE_H
#define MUZZLE_H

#include "Utils/ObjectPointer.h"
#include "TimerManager.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/MathTypes.h>

struct IPersistantDebug;

namespace components {
	class muzzle final : public IEntityComponent {
		using PositiveFloatLowRange = Schematyc::Range<0, 10>;
		using PositiveFloatMiddleRange = Schematyc::Range<0, 500>;
		using PositiveFloatHighRange = Schematyc::PositiveFloat;
		using PositiveIntLowRange = Schematyc::Range<0, 16, 0, 16, int32>;
		using PositiveIntMiddleRange = Schematyc::Range<0, 640, 0, 640, int32>;
	
	public:
		muzzle() = default;
	
		template <typename data_t>
		muzzle(data_t)
			:	damage_{ data_t::damage_ }
			,	cooldown_time_{ data_t::cooldown_time_ }
			,	spread_{ data_t::spread_ }
			,	contact_impulse_{ data_t::contact_impulse_ }
			,	number_of_projectiles_{ data_t::number_of_projectiles_ }
			,	max_distance_{ data_t::max_distance_ }
			,	is_automatic_{ data_t::is_automatic_ }
		{}
	
		friend void ReflectType(Schematyc::CTypeDesc<muzzle>& desc);
	
		template <typename data_t>
		auto reset_with()
		{
			damage_ = data_t::damage_;
			cooldown_time_ = data_t::cooldown_time_;
			spread_ = data_t::spread_;
			contact_impulse_ = data_t::contact_impulse_;
			number_of_projectiles_ = data_t::number_of_projectiles_;
			max_distance_ = data_t::max_distance_;
			is_automatic_ = data_t::is_automatic_;
		}
	
	private:
		void Initialize() override;
		void OnShutDown() override;
		Cry::Entity::EventFlags GetEventMask() const override;
		void ProcessEvent(const SEntityEvent& event) override;
		ComponentEventPriority GetEventPriority() const override;
	
#ifndef RELEASE
		ObjectPointer<IPersistantDebug> debugger_{};
#endif // !RELEASE
	
		TimerId cooldown_timer_id_{};
		PositiveIntMiddleRange damage_{};
		PositiveFloatLowRange cooldown_time_{};
		PositiveFloatLowRange spread_{};
		PositiveFloatMiddleRange contact_impulse_{};
		PositiveIntLowRange number_of_projectiles_{};
		PositiveFloatHighRange max_distance_{ 100.0f };
		bool is_automatic_{};
		bool is_active_{};
	};
}	// namespace components

#endif // !MUZZLE_H