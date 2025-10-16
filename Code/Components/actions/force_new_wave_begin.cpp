#include "Components/actions/force_new_wave_begin.h"
#include "Components/wave_manager/wave_manager.h"
#include "TimerManager.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_force_new_wave_begin_action_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(tls::actions::force_new_wave_begin));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_force_new_wave_begin_action_component);

namespace tls::actions {
	void ReflectType(Schematyc::CTypeDesc<force_new_wave_begin>& desc)
	{
		desc.SetGUID("{A264F97C-6482-477E-8477-772483EBCE9C}"_cry_guid);
		desc.SetEditorCategory("Game Actions");
		desc.SetName(Schematyc::CTypeName("forcenewwavebegineactioncomponent"));
		desc.SetLabel("Force New Wave Begin");
		desc.SetDescription("Allow to Force the begining of new Wave");
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
	}

	void force_new_wave_begin::Initialize()
	{
		DevelopmentTools::add_action_listener(this, "player");
	}

	void force_new_wave_begin::OnAction(const ActionId& action, int activation_mode, float value)
	{
		using namespace DevelopmentTools;

		if (activation_mode != eAAM_OnPress)
			return;

		if ((strcmp(action.c_str(), "force_new_wave_begin") == 0)) {
			const auto wave_manager_entity = search_entity_by_name("wave_manager");
			CRY_ASSERT(wave_manager_entity, "Wave Manager Entity must exist");

			const auto wave_manager_component =
				get_component_from_entity<components::wave_manager_component>(*wave_manager_entity);
			CRY_ASSERT(wave_manager_component, "Wave Manager Entity must have wave_manager_component");

			auto& timer_manager = TimerManager::instance();
			if (timer_manager.is_timer_active(wave_manager_component->new_wave_timer_id_))
				timer_manager.finish_timer(wave_manager_component->new_wave_timer_id_);
		}
	}
}	// namespace tls::actions