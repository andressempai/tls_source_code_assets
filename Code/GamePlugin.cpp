#include "StdAfx.h"
#include "GamePlugin.h"
#include "types/inventory_types.h"
#include "types/ammunition_types.h"
#include "BehaviorTreeNodes/BehaviorTreeNodesRegistrator.h"
#include "Datas/CharacterData.h"
#include "TimerManager.h"
#include "systems/enemy_system.h"

#include <IGameObjectSystem.h>
#include <IGameObject.h>
#include <CrySchematyc/Env/IEnvRegistry.h>
#include <CrySchematyc/Env/EnvPackage.h>
#include <CrySchematyc/Utils/SharedString.h>
#include <CryCore/Platform/platform_impl.inl>
#include <CrySystem/ConsoleRegistration.h>

CGamePlugin::~CGamePlugin()
{
	gEnv->pSystem->GetISystemEventDispatcher()->RemoveListener(this);

	if (gEnv->pSchematyc)
		gEnv->pSchematyc->GetEnvRegistry().DeregisterPackage(CGamePlugin::GetCID());

	gEnv->pConsole->UnregisterVariable("dv_DebugRaycast");
	gEnv->pConsole->UnregisterVariable("dv_DebugTrigger");
	gEnv->pConsole->UnregisterVariable("cl_resolution_index");
	gEnv->pConsole->UnregisterVariable("cl_sensitivity");
	gEnv->pConsole->UnregisterVariable("cl_fov");
}

bool CGamePlugin::Initialize(SSystemGlobalEnvironment& env, const SSystemInitParams& initParams)
{
	gEnv->pSystem->GetISystemEventDispatcher()->RegisterListener(this, "CGamePlugin");

	EnableUpdate(EUpdateStep::BeforeRender, true);

#ifndef RELEASE
	REGISTER_INT("dv_DebugRaycast", 0, VF_DEV_ONLY, "Debug Raycast");
	REGISTER_INT("dv_DebugTrigger", 0, VF_DEV_ONLY, "Debug Triggers");
#endif // !RELEASE

	ConsoleRegistrationHelper::Register(
			"cl_resolution_index"
		,	&resolution_index_
		,	default_resolution_index_
		,	VF_DUMPTODISK | VF_READONLY
		,	"Set a Index to use Certain Window Resolution"
	);

	ConsoleRegistrationHelper::Register(
			"cl_fov"
		,	&fov_
		,	default_fov_
		,	VF_DUMPTODISK
		,	"Set field of view!"
	);

	ConsoleRegistrationHelper::Register(
			"cl_sensitivity"
		,	&sensitivity_
		,	default_sensitivity_
		,	VF_DUMPTODISK
		,	"Set mouse sensitivity!"
	);

	return true;
}

void CGamePlugin::UpdateBeforeRender()
{
#ifndef RELEASE
	if (gEnv->IsEditing())
		return;
#endif // !RELEASE

	const auto frame_time = gEnv->pTimer->GetFrameTime();
	TimerManager::instance().consume_all_timers(frame_time);
	
	static constexpr auto remover_timer_interval = 2.0;
	static auto time_before_remove_finished_timer = remover_timer_interval;
	if (time_before_remove_finished_timer -= frame_time; time_before_remove_finished_timer <= 0.0) {
		time_before_remove_finished_timer = remover_timer_interval;
	
		TimerManager::instance().prepare_for_remove_finished_timers();
		TimerManager::instance().remove_finished_timers();
	}

	if (not can_update_time_elapsed_)
		return;

	if (time_elapsed_ += frame_time; time_elapsed_ >= 1.0f) {
		time_elapsed_ = 0.0;
		
		++total_time_elapsed_;

		SUIArguments args{};
		args.AddArgument(total_time_elapsed_ % 60);
		args.AddArgument(total_time_elapsed_ / 60);
		ui_system_->get_ui_element<player_hud>().CallFunction("update_time_elapsed", args);
	}

	if (new_wave_timer_id_) {
		SUIArguments args{};
		args.AddArgument(TimerManager::instance().remaining_time(*new_wave_timer_id_));
		args.AddArgument(false);
		ui_system_->get_ui_element<player_hud>().CallFunction("update_current_game_info", args);
	}
}

void CGamePlugin::OnSystemEvent(ESystemEvent event, UINT_PTR wparam, UINT_PTR lparam)
{
	switch (event) {
		case ESYSTEM_EVENT_GAME_POST_INIT:
		{
#ifndef RELEASE
			if (not gEnv->IsEditor())
#endif // !RELEASE
				gEnv->pConsole->ExecuteString("map main_menu", false, true);

			ui_system_ = &tls::systems::boomer_shooter_ui_system_t::instance();
		}
		break;

		case ESYSTEM_EVENT_REGISTER_SCHEMATYC_ENV:
		{
			auto staticAutoRegisterLambda = [](Schematyc::IEnvRegistrar& registrar)
			{
				Detail::CStaticAutoRegistrar<Schematyc::IEnvRegistrar&>::InvokeStaticCallbacks(registrar);

				auto scope = registrar.Scope(IEntity::GetEntityScopeGUID());
				
				components::weapon_inventory::register_component(scope);
				components::pistol_ammunition::register_component(scope);
				components::shotgun_ammunition::register_component(scope);

				register_behavior_tree_nodes();
			};

			if (gEnv->pSchematyc) {
				gEnv->pSchematyc->GetEnvRegistry().RegisterPackage(
					stl::make_unique<Schematyc::CEnvPackage>(
							CGamePlugin::GetCID()
						,	"EntityComponents"
						,	"Crytek GmbH"
						,	"Components"
						,	staticAutoRegisterLambda
					)
				);
			}
		}
		break;
		
		case ESYSTEM_EVENT_LEVEL_GAMEPLAY_START:
		{
			ui_system_->clear_user_interface_stack();

			if (strcmp(gEnv->pGameFramework->GetLevelName(), "village") == 0) {
				systems::enemy_system::instance().initialize(50);
				ui_system_->stack_user_interface<player_hud>();
				can_update_time_elapsed_ = true;
			}
			else if (strcmp(gEnv->pGameFramework->GetLevelName(), "main_menu") == 0) {
				ui_system_->stack_user_interface<main_menu>();
				can_update_time_elapsed_ = false;
			}

			enemy_death_count_ = 0;
			time_elapsed_ = 0.0;
			total_time_elapsed_ = 0;
		}
		break;

		case ESYSTEM_EVENT_LEVEL_UNLOAD_START:
			TimerManager::instance().clear();
		break;
	}
}

void CGamePlugin::count_enemy_death()
{
	++enemy_death_count_;

	SUIArguments args{};
	args.AddArgument(enemy_death_count_);
	ui_system_->get_ui_element<player_hud>().CallFunction("update_dead_counter", args);
}

void CGamePlugin::stop_update_time_elapsed()
{
	can_update_time_elapsed_ = false;
}

void CGamePlugin::fetch_changes()
{
	auto& configuration_menu_ui_element = ui_system_->get_ui_element<configuration_menu>();

	TUIData ui_element_resolution_index_var{};
	configuration_menu_ui_element.GetVariable("resolution_index", ui_element_resolution_index_var);
	resolution_index_ = *ui_element_resolution_index_var.GetPtr<int32>();

	TUIData ui_element_resolution_width_var{};
	configuration_menu_ui_element.GetVariable("resolution_width", ui_element_resolution_width_var);
	gEnv->pConsole->ExecuteString(
			DevelopmentTools::make_formarted_string("r_Width %d", *ui_element_resolution_width_var.GetPtr<int32>())
		,	false
		,	true
	);

	TUIData ui_element_resolution_height_var{};
	configuration_menu_ui_element.GetVariable("resolution_height", ui_element_resolution_height_var);
	gEnv->pConsole->ExecuteString(
			DevelopmentTools::make_formarted_string("r_Height %d", *ui_element_resolution_height_var.GetPtr<int32>())
		,	false
		,	true
	);

	TUIData ui_element_fov_var{};
	configuration_menu_ui_element.GetVariable("field_of_view", ui_element_fov_var);
	fov_ = CLAMP(*ui_element_fov_var.GetPtr<int32>(), 10, 90);

	TUIData ui_element_sensisitivity_var{};
	configuration_menu_ui_element.GetVariable("sensitivity", ui_element_sensisitivity_var);
	sensitivity_ = CLAMP(*ui_element_sensisitivity_var.GetPtr<f32>(), 0.1f, 2.0f);
}

CRYREGISTER_SINGLETON_CLASS(CGamePlugin)