#ifndef EXIT_CONFIGURAION_H
#define EXIT_CONFIGURAION_H

#include <CrySystem/Scaleform/IFlashUI.h>

#include <string_view>

using namespace std::string_view_literals;

namespace UIListeners {
	struct ExitConfiguration final : public IUIElementEventListener
	{
		void OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args) override;
	
		static constexpr auto event_name_ = "exit_configuration"sv;
	};
}	// namespace UIListeners

#endif // !EXIT_CONFIGURAION_H