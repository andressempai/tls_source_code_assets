#include "UIListeners/QuitGameListener.h"
#include "systems/ui_system.h"
#include "DevelopmentTools.h"

#include <CrySystem/IConsole.h>

namespace UIListeners {
	void QuitGameListener::OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args)
	{
		if (strcmp(event.sName, "QuitGame") == 0) {
			const auto user_interface = tls::systems::boomer_shooter_ui_system_t::instance().top_user_interface();
			DevelopmentTools::set_ui_element_visible(*user_interface, false);

			gEnv->pConsole->ExecuteString("quit");
		}
	}
}	// namespace UIListeners