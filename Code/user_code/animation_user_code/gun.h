#ifndef USER_CODE_ANIMATION_WEAPON_H
#define USER_CODE_ANIMATION_WEAPON_H

#include "TimerManager.h"
#include "Utils/shake_params.h"

#include <string_view>

struct IEntity;
struct SControllerDef;
struct IActionController;
class IAction;

template<class _I>
class _smart_ptr;

using IActionPtr = _smart_ptr<IAction>;
using FragmentID = int;

namespace user_code::animation {
	struct gun {
		template <typename data_t>
		explicit gun(data_t)
			: shake_params_{
						data_t::pos_shake_frequency_
					,	data_t::rot_shake_frequency_
					,	data_t::pos_shake_amplitude_
					,	data_t::rot_shake_amplitude_
					,	data_t::shake_duration_
				}
			,	tag_name_{ data_t::animation_tag_name_ }
			,	cooldown_time_{ data_t::cooldown_time_ }
			,	is_automatic_{ data_t::is_automatic_ }
		{}

		void subscribe_to_game_events();
		void unsubscribe_to_game_events();
		void initialize(
				IEntity** entity
			,	const SControllerDef** controller_definition
			,	IActionController** action_controller
		);
		void process_event(const SEntityEvent& event);

		static constexpr auto FRAGMENT_ID_INVALID = -1;

		tls::utils::shake_params shake_params_{};
		std::string_view tag_name_{};

		IEntity** entity_{};
		const SControllerDef** controller_definition_{};
		IActionController** action_controller_{};

		TimerId cooldown_timer_id_{};

		IActionPtr idle_action_{};
		IActionPtr shoot_action_{};

		FragmentID idle_fragment_id_{ FRAGMENT_ID_INVALID };
		FragmentID shoot_fragment_id_{ FRAGMENT_ID_INVALID };

		f32 cooldown_time_{};
		bool is_automatic_{};
		bool is_active_{};
	};
}	// namespace user_code::animation

#endif // !USER_CODE_ANIMATION_WEAPON_H