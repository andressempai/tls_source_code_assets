#ifndef COMPONENTS_LIVING_PHYSIC_H
#define COMPONENTS_LIVING_PHYSIC_H

#include "Utils/character_dimensions.h"
#include "Utils/character_dynamics.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class living_physics final : public IEntityComponent
	#ifndef RELEASE
		,	public IEntityComponentPreviewer
	#endif // !RELEASE
	{
	public:
		living_physics() = default;
	
		template <typename data_t>
		living_physics(data_t)
			:	dimensions_{
						data_t::stand_height_
					,	data_t::radius_
					,	data_t::stand_height_eyes_
					,	data_t::ground_contact_epsilon_
					,	data_t::can_use_capsule_
				}
			,	dynamics_{
						Vec3(0.0f, 0.0f, data_t::gravity_)
					,	data_t::mass_
					,	data_t::air_control_
					,	data_t::air_resistance_
					,	data_t::inertia_
					,	data_t::inertia_acceleration_
					,	data_t::can_use_custom_gravity_
				}
		{}
	
		friend void ReflectType(Schematyc::CTypeDesc<living_physics>& desc);
	
		template <typename data_t>
		void reset_with()
		{
			dimensions_ = tls::utils::character_dimensions{
					data_t::stand_height_
				,	data_t::radius_
				,	data_t::stand_height_eyes_
				,	data_t::ground_contact_epsilon_
				,	data_t::can_use_capsule_
			};
	
			dynamics_ = tls::utils::character_dynamics{
					Vec3(0.0f, 0.0f, data_t::gravity_)
				,	data_t::mass_
				,	data_t::air_control_
				,	data_t::air_resistance_
				,	data_t::inertia_
				,	data_t::inertia_acceleration_
				,	data_t::can_use_custom_gravity_
			};
	
			release_physical_entity();
			physicalize();
		}
	
		void release_physical_entity();
	
	private:
		void Initialize() override;
		void OnShutDown() override;
		Cry::Entity::EventFlags GetEventMask() const override;
		void ProcessEvent(const SEntityEvent& event) override;
	
		void physicalize();
	
	#ifndef RELEASE
		IEntityComponentPreviewer* GetPreviewer() override
		{
			return this;
		}
	
		void SerializeProperties(Serialization::IArchive& archive) override {}
		void Render(const IEntity& entity, const IEntityComponent& component, SEntityPreviewContext& context) const override;
	#endif // !RELEASE
	
		tls::utils::character_dimensions dimensions_{};
		tls::utils::character_dynamics dynamics_{};
		int slot_{ -1 };
	};
}	// namespace components

#endif // !COMPONENTS_LIVING_PHYSIC_H