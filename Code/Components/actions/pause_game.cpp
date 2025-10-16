#include "pause_game.h"
#include "systems/ui_system.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_pause_game_action_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(tls::actions::pause_game));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_pause_game_action_component);

namespace tls::actions {
	void ReflectType(Schematyc::CTypeDesc<pause_game>& desc)
	{
		desc.SetGUID("{A2A1F566-F7E6-44FA-AE99-D84860121273}"_cry_guid);
		desc.SetEditorCategory("Game Actions");
		desc.SetName(Schematyc::CTypeName("pausegameactioncomponent"));
		desc.SetLabel("Pause Game");
		desc.SetDescription("Allow Entity to Pause Game");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
	}

	void pause_game::Initialize()
	{
		DevelopmentTools::add_action_listener(this, "player");
	}

	void pause_game::OnAction(const ActionId& action, int activation_mode, float value)
	{
		if (activation_mode != eAAM_OnPress)
			return;

		if ((strcmp(action.c_str(), "pause_game") == 0)) {
			DevelopmentTools::pause_game();
			DevelopmentTools::disable_action_map("player");
			tls::systems::boomer_shooter_ui_system_t::instance().stack_user_interface<pause_menu>();
		}
	}
}	// namespace tls::actions