#ifndef WAVE_MANAGER_H
#define WAVE_MANAGER_H

#include "Utils/ObjectPointer.h"
#include "TimerManager.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/MathTypes.h>

#include <vector>
#include <bitset>

namespace tls::actions {
	class force_new_wave_begin;
}	// namespace tls::actions

namespace components {
	class wave_manager_component final : public IEntityComponent {
		using completed_enemy_spawner_mask_type = std::bitset<10>;
		using time_period = Schematyc::Range<1, 60>;

		enum struct reward_type {
				shotgun
			,	rifle
			,	double_barrel_shotgun
			,	no_more
		};

		friend class tls::actions::force_new_wave_begin;

	public:
		friend void ReflectType(Schematyc::CTypeDesc<wave_manager_component>&);

	private:
		void Initialize() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;

		std::vector<ObjectPointer<IEntity>> still_wave_start_entities_{};
		TimerId new_wave_timer_id_{};
		TimerId give_reward_timer_id_{};
		int32 enemies_to_defeat_in_current_wave_{};
		int32 amount_of_linked_entities_{};
		completed_enemy_spawner_mask_type completed_enemy_spawner_mask_{};
		time_period time_before_start_new_wave_{ 10.0f };
		time_period time_before_give_reward_{ 5.0f };
		reward_type reward_type_{};
		uint32 wave_amount_{};
	};
}	// namespace components

#endif // !WAVE_MANAGER_H