#ifndef USER_CODE_BODY_PLAYER_H
#define USER_CODE_BODY_PLAYER_H

#include "Utils/ObjectPointer.h"
#include "TimerManager.h"

namespace tls::utils {
	template <typename data_t, typename... child_t>
	class body_part;
}	// namespace tls::utils

struct PlayerSpineBodyData;

namespace user_code::body {
	class player {
	public:
		void initialize(IEntity** entity);
		void on_shutdown();
		void subscribe_to_game_events();
		void unsubscribe_to_game_events();

	private:
		IEntity** entity_{};
		ObjectPointer<tls::utils::body_part<PlayerSpineBodyData>> body_{};
		TimerId dead_timer_id_{};
	};
}	// namespace user_code::body

#endif // !USER_CODE_BODY_PLAYER_H