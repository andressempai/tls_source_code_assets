#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "TimerManager.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/MathTypes.h>

template <typename data_t, typename = void>
struct try_get_cooldown_time_value {
	static constexpr auto value = 0.0f;
};

template <typename data_t>
struct try_get_cooldown_time_value<data_t, std::void_t<decltype(data_t::cooldown_time_)>> {
	static constexpr auto value = data_t::cooldown_time_;
};

template <typename data_t, typename = void>
struct try_get_is_automatic_value {
	static constexpr auto value = false;
};

template <typename data_t>
struct try_get_is_automatic_value<data_t, std::void_t<decltype(data_t::is_automatic_)>> {
	static constexpr auto value = data_t::is_automatic_;
};

template <typename data_t, typename = void>
struct try_get_bullets_per_shot_value {
	static constexpr auto value = false;
};

template <typename data_t>
struct try_get_bullets_per_shot_value<data_t, std::void_t<decltype(data_t::bullets_per_shot_)>> {
	static constexpr auto value = data_t::bullets_per_shot_;
};

namespace components {
	class magazine final : public IEntityComponent {
		using PositiveInt = Schematyc::Range<0, 150, 0, 150, int32>;

	public:
		magazine() = default;
		
		template <typename data_t>
		magazine(data_t)
			:	size_{ data_t::magazine_size_ }
			,	capacity_{ data_t::magazine_capacity_ }
			,	bullets_per_shot_{ try_get_bullets_per_shot_value<data_t>::value }
			,	cooldown_time_{ try_get_cooldown_time_value<data_t>::value }
			,	is_automatic_{ try_get_is_automatic_value<data_t>::value }
		{}
	
		friend void ReflectType(Schematyc::CTypeDesc<magazine>& desc);
	
		template <typename data_t>
		auto reset_with()
		{
			size_= data_t::magazine_size_;
			capacity_ = data_t::magazine_capacity_;
			bullets_per_shot_ = try_get_bullets_per_shot_value<data_t>::value;
			cooldown_time_ = try_get_cooldown_time_value<data_t>::value;
			is_automatic_ = try_get_is_automatic_value<data_t>::value;
		}
	
		int32 size() const
		{
			return size_.value;
		}
	
		int32 capacity() const
		{
			return capacity_.value;
		}
	
		bool is_full() const
		{
			return size_.value >= capacity_.value;
		}
	
		bool is_empty() const
		{
			return size_.value <= 0;
		}
	
		int32 remove(int32 amount);
		void restore(int32 amount);
	
	private:
		void Initialize() override;
		void OnShutDown() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
		ComponentEventPriority GetEventPriority() const override;
	
		void update_player_hud();
	
		TimerId cooldown_timer_id_{};
	
		PositiveInt size_{};
		PositiveInt capacity_{};
		int32 bullets_per_shot_{};
		f32 cooldown_time_{};
		bool is_automatic_{};
		bool is_active_{};
	};
}	// namespace components

#endif // !MAGAZINE_H