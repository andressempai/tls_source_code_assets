#include "UIListeners/OpenConfiguration.h"
#include "systems/ui_system.h"

namespace UIListeners {
	void OpenConfiguration::OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args)
	{
		if (strcmp(event.sName, "ConfigurateGame") == 0) {
			auto& ui_system = tls::systems::boomer_shooter_ui_system_t::instance();
			ui_system.stack_user_interface<configuration_menu>();
			ui_system.call_ui_function<configuration_menu>(
					"initialize_configuration_menu_attributes_and_info"
				,	DevelopmentTools::get_cvar_as_float("cl_resolution_index")
				,	DevelopmentTools::get_cvar_as_int("r_Width")
				,	DevelopmentTools::get_cvar_as_int("r_Height")
				,	DevelopmentTools::get_cvar_as_int("cl_fov")
				,	DevelopmentTools::get_cvar_as_float("cl_sensitivity")
			);
		}
	}
}	// namespace UIListeners