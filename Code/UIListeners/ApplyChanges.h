#ifndef APPLY_CHANGES_H
#define APPLY_CHANGES_H

#include <CrySystem/Scaleform/IFlashUI.h>

#include <string_view>

using namespace std::string_view_literals;

namespace UIListeners {
	struct ApplyChanges final : public IUIElementEventListener
	{
		void OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args) override;
	
		static constexpr auto event_name_ = "apply_changes"sv;
	};
}	// namespace UIListeners

#endif // !APPLY_CHANGES_H