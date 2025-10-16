#include "UIListeners/ExitConfiguration.h"
#include "systems/ui_system.h"

namespace UIListeners {
	void ExitConfiguration::OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args)
	{
		if (strcmp(event.sName, "ExitConfiguration") == 0)
			tls::systems::boomer_shooter_ui_system_t::instance().pop_user_interface();
	}
}	// namespace UIListeners