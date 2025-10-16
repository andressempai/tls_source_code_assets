#ifndef USER_CODE_ANIMATON_ZOMBIE_H
#define USER_CODE_ANIMATON_ZOMBIE_H

#include "TimerManager.h"
#include "Utils/ObjectPointer.h"

struct IEntity;
struct SEntityEvent;
struct SControllerDef;
struct IActionController;
class IAction;

template<class _I>
class _smart_ptr;

using IActionPtr = _smart_ptr<IAction>;
using TagID = int;
using FragmentID = TagID;

namespace user_code::animation {
	class zombie {
	public:
		zombie();

		void subscribe_to_game_events();
		void unsubscribe_to_game_events();
		void initialize(
				IEntity** entity
			,	const SControllerDef** controller_definition
			,	IActionController** action_controller
		);
		void process_event(const SEntityEvent& event);

		bool is_still_stunned() const
		{
			return is_still_stunned_;
		}

	private:
		static constexpr auto FRAGMENT_ID_INVALID = -1;

#ifndef RELEASE
		ObjectPointer<struct IPersistantDebug> debugger_;
#endif // !RELEASE

		IActionPtr idle_action_{};
		IActionPtr walk_action_{};
		IActionPtr stunned_action_{};
		IActionPtr attacking_action_{};

		TimerId attacking_timer_id_{};
		TimerId hit_reaction_timer_id_{};

		FragmentID idle_fragmend_id_{ FRAGMENT_ID_INVALID };
		FragmentID walk_fragmend_id_{ FRAGMENT_ID_INVALID };
		FragmentID melee_fragment_id_{ FRAGMENT_ID_INVALID };
		FragmentID hit_reaction_fwd_fragment_id_{ FRAGMENT_ID_INVALID };

		IEntity** entity_{};
		const SControllerDef** controller_definition_{};
		IActionController** action_controller_{};

		bool is_idle_{ true };
		bool is_attacking_{};
		bool is_stunned_{};
		bool is_dead_{};
		bool is_still_stunned_{};
		bool apply_root_motion_{};
	};
}	// namespace user_code::animation

#endif // !USER_CODE_ANIMATON_ZOMBIE_H