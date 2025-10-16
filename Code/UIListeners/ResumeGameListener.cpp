#include "UIListeners/ResumeGameListener.h"
#include "systems/ui_system.h"

#include <CrySystem/IConsole.h>

namespace UIListeners {
	void ResumeGameListener::OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args)
	{
		if (strcmp(event.sName, "ResumeGame") == 0) {
			DevelopmentTools::resume_game();
			DevelopmentTools::enable_action_map("player");
			tls::systems::boomer_shooter_ui_system_t::instance().pop_user_interface();
		}
	}
}	// namespace UIListeners