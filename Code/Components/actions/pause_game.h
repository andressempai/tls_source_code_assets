#ifndef PAUSE_GAME_H
#define PAUSE_GAME_H

#include <CryEntitySystem/IEntityComponent.h>
#include <CryAction/IActionMapManager.h>

namespace tls::actions {
	class pause_game final : public IEntityComponent, public IActionListener {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<pause_game>& desc);
	
	private:
		void Initialize() override;
		void OnAction(const ActionId& action, int activation_mode, float value) override;
	};
}	// namespace tls::actions

#endif // !PAUSE_GAME_H