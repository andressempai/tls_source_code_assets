#ifndef USER_CODE_ANIMATION_PERDEROS_H
#define USER_CODE_ANIMATION_PERDEROS_H

#include "Utils/ObjectPointer.h"

struct IEntity;
struct SEntityEvent;
struct SControllerDef;
struct IActionController;
class IAction;
struct IPersistantDebug;

template<class _I>
class _smart_ptr;

using IActionPtr = _smart_ptr<IAction>;
using FragmentID = int;

namespace user_code::animation {
	class perderos {
	public:
		perderos();

		void subscribe_to_game_events();
		void unsubscribe_to_game_events();
		void initialize(
				IEntity** entity
			,	const SControllerDef** controller_definition
			,	IActionController** action_controller
		);
		void process_event(const SEntityEvent& event);

	private:
		static constexpr auto FRAGMENT_ID_INVALID = -1;

#ifndef RELEASE
		ObjectPointer<IPersistantDebug> debugger_;
#endif // !RELEASE

		ObjectPointer<const IEntity> target_entity_{};

		IActionPtr idle_action_{};
		IActionPtr walk_action_{};
		IActionPtr stunned_action_{};
		IActionPtr attacking_action_{};

		FragmentID idle_fragmend_id_{ FRAGMENT_ID_INVALID };
		FragmentID walk_fragmend_id_{ FRAGMENT_ID_INVALID };
		FragmentID melee_fragment_id_{ FRAGMENT_ID_INVALID };
		FragmentID left_melee_fragment_id_{ FRAGMENT_ID_INVALID };
		FragmentID right_melee_fragment_id_{ FRAGMENT_ID_INVALID };
		FragmentID hit_reaction_fwd_fragment_id_{ FRAGMENT_ID_INVALID };

		IEntity** entity_{};
		const SControllerDef** controller_definition_{};
		IActionController** action_controller_{};

		bool is_idle_{ true };
		bool is_attacking_{};
		bool is_stunned_{};
		bool is_dead_{};
	};
}	// namespace user_code::animation

#endif // !USER_CODE_ANIMATION_PERDEROS_H