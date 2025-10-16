#ifndef MEDKIT_H
#define MEDKIT_H

#include "Utils/health_pack.h"
#include "TimerManager.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/MathTypes.h>

namespace components {
	class medkit final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<medkit>& desc);
	
		void respawn_immediately();
	
	private:
		void Initialize() override;
		void OnShutDown() override;
	
		void collect(IEntity& other_entity);
	
		Matrix34 initial_transforn_{ IDENTITY };
		tls::utils::health_pack health_pack_{ tls::utils::large_health_pack };
		TimerId respawn_timer_id_{};
		Schematyc::PositiveFloat respawn_time_{ 60.0f };
		bool was_collected_{};
	};
}	// namespace components

#endif // !MEDKIT_H