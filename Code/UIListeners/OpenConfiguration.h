#ifndef OPEN_CONFIGURAION_H
#define OPEN_CONFIGURAION_H

#include <CrySystem/Scaleform/IFlashUI.h>

#include <string_view>

using namespace std::string_view_literals;

namespace UIListeners {
	struct OpenConfiguration final : public IUIElementEventListener
	{
		void OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args) override;
	
		static constexpr auto event_name_ = "open_configuration"sv;
	};
}	// namespace UIListeners

#endif // !OPEN_CONFIGURAION_H