#ifndef RESET_CHANGES_H
#define RESET_CHANGES_H

#include <CrySystem/Scaleform/IFlashUI.h>

#include <string_view>

using namespace std::string_view_literals;

namespace UIListeners {
	struct ResetChanges final : public IUIElementEventListener
	{
		void OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args) override;
	
		static constexpr auto event_name_ = "reset_changes"sv;
	};
}	// namespace UIListeners

#endif // !RESET_CHANGES_H