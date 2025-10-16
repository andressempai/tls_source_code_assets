#ifndef GAME_PLUGIN_H
#define GAME_PLUGIN_H

#include "systems/ui_system.h"

#include <CrySystem/ICryPlugin.h>
#include <CryGame/IGameFramework.h>
#include <CryAction/IActionMapManager.h>

class CGamePlugin : public Cry::IEnginePlugin, public ISystemEventListener {
public:
	CRYINTERFACE_SIMPLE(Cry::IEnginePlugin)
	CRYGENERATE_SINGLETONCLASS_GUID(CGamePlugin, "Blank", "f01244b0-a4e7-4dc6-91e1-0ed18906fe7c"_cry_guid)

	virtual ~CGamePlugin();
	
	// Cry::IEnginePlugin
	const char* GetCategory() const override { return "Game"; }
	bool Initialize(SSystemGlobalEnvironment& env, const SSystemInitParams& initParams) override;
	void UpdateBeforeRender() final;
	// ~Cry::IEnginePlugin

	// ISystemEventListener
	virtual void OnSystemEvent(ESystemEvent event, UINT_PTR wparam, UINT_PTR lparam) override;
	// ~ISystemEventListener

	static CGamePlugin* GetInstance()
	{
		return cryinterface_cast<CGamePlugin>(CGamePlugin::s_factory.CreateClassInstance().get());
	}

	void count_enemy_death();
	void stop_update_time_elapsed();
	void fetch_changes();

	auto give_me_new_wave_timer_id(ObjectPointer<class TimerId> new_wave_timer_id) -> void
	{
		new_wave_timer_id_ = new_wave_timer_id;
	}

	auto send_back_new_wave_timer_id() -> void
	{
		new_wave_timer_id_.reset();
	}

	auto time_elapsed() const -> int32
	{
		return total_time_elapsed_;
	}

	auto enemies_killed() const -> uint32
	{
		return enemy_death_count_;
	}

private:
	static constexpr auto default_resolution_index_ = 1;
	static constexpr auto default_fov_ = 45;
	static constexpr auto default_sensitivity_ = 1.0f;

	ObjectPointer<tls::systems::boomer_shooter_ui_system_t> ui_system_{};

	ObjectPointer<class TimerId> new_wave_timer_id_{};

	int32 resolution_index_{ default_resolution_index_ };
	int32 fov_{ default_fov_ };
	f32 sensitivity_{ default_sensitivity_ };

	uint32 enemy_death_count_{};

	f32 time_elapsed_{};
	int32 total_time_elapsed_{};
	bool can_update_time_elapsed_{};
};

#endif // !GAME_PLUGIN_H