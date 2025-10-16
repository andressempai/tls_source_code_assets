#include "UIListeners/ApplyChanges.h"
#include "GamePlugin.h"

namespace UIListeners {
	void ApplyChanges::OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args)
	{
		if (strcmp(event.sName, "ApplyChanges") == 0)
			CGamePlugin::GetInstance()->fetch_changes();
	}
}	// namespace UIListeners