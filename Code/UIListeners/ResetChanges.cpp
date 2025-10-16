#include "UIListeners/ResetChanges.h"
#include "GamePlugin.h"

namespace UIListeners {
	void ResetChanges::OnUIEvent(IUIElement* pSender, const SUIEventDesc& event, const SUIArguments& args)
	{
		if (strcmp(event.sName, "ResetChanges") == 0)
			CGamePlugin::GetInstance()->fetch_changes();
	}
}	// namespace UIListeners