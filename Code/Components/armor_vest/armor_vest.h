#ifndef ARMOR_VEST_H
#define ARMOR_VEST_H

#include "Utils/armor.h"
#include "TimerManager.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/MathTypes.h>

namespace components {
	class armor_vest final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<armor_vest>& desc);
	
		void respawn_immediately();
	
	private:
		void Initialize() override;
		void OnShutDown() override;
	
		void collect(IEntity& other_entity);
	
		Matrix34 initial_transforn_{ IDENTITY };
		tls::utils::armor armor_{ tls::utils::large_armor };
		TimerId respawn_timer_id_{};
		Schematyc::PositiveFloat respawn_time_{ 60.0f };
		bool was_collected_{};
	};
}	// namespace components

#endif // !ARMOR_VEST_H