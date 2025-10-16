#ifndef USER_CODE_ANIMATION_PLAYER_H
#define USER_CODE_ANIMATION_PLAYER_H

struct IEntity;
struct SControllerDef;
struct IActionController;
class IAction;

template<class _I>
class _smart_ptr;

using IActionPtr = _smart_ptr<IAction>;
using TagID = int;
using FragmentID = TagID;

namespace user_code::animation {
	struct player {

		void subscribe_to_game_events();
		void unsubscribe_to_game_events();

		void initialize(
				IEntity** entity
			,	const SControllerDef** controller_definition
			,	IActionController** action_controller
		);
		void process_event(const SEntityEvent& event);

		static constexpr auto FRAGMENT_ID_INVALID = -1;
		static constexpr auto TAG_ID_INVALID = -1;

		IEntity** entity_{};
		const SControllerDef** controller_definition_{};
		IActionController** action_controller_{};

		IActionPtr idle_action_{};
		IActionPtr walk_action_{};
		IActionPtr shoot_action_{};
		IActionPtr lower_weapon_action_{};
		IActionPtr raise_weapon_action_{};
		IActionPtr current_action_{};

		FragmentID idle_fragmend_id_{ FRAGMENT_ID_INVALID };
		FragmentID walk_fragmend_id_{ FRAGMENT_ID_INVALID };
		FragmentID shoot_fragment_id_{ FRAGMENT_ID_INVALID };
		FragmentID lower_weapon_fragment_id_{ FRAGMENT_ID_INVALID };
		FragmentID raise_weapon_fragment_id_{ FRAGMENT_ID_INVALID };
		TagID current_weapon_animation_tag_{ TAG_ID_INVALID };

		bool is_idle_{ true };
		bool is_switching_weapon_{};
	};
}	// namespace user_code::animation

#endif // !USER_CODE_ANIMATION_PLAYER_H