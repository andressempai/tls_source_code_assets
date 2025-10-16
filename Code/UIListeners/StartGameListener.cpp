#include "StartGameListener.h"
#include "systems/ui_system.h"

#include <CrySystem/IConsole.h>

namespace UIListeners {
	void StartGameListener::OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args)
	{
		if (strcmp(event.sName, "StartGame") == 0) {
			gEnv->pConsole->ExecuteString("map village", false, true);
			tls::systems::boomer_shooter_ui_system_t::instance().pop_user_interface();
		}
	}
}	// namespace UIListeners