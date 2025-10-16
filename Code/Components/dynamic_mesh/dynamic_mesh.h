#ifndef DYNAMIC_MESH_H
#define DYNAMIC_MESH_H

#include "Utils/simulation_params.h"
#include "Utils/mesh_params.h"
#include "Utils/dynamic_mesh_type.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace mp {
	template <typename t, typename = void>
	struct has_enable_physics {
		static constexpr auto value = true;
	};

	template <typename t>
	struct has_enable_physics<t, std::void_t<decltype(t::enable_physics_)>> {
		static constexpr auto value = t::enable_physics_;
	};

	template <typename t, typename = void>
	struct has_custom_gravity {
		static constexpr auto value = false;
	};

	template <typename t>
	struct has_custom_gravity<t, std::void_t<decltype(t::has_custom_gravity_)>> {
		static constexpr auto value = true;
	};

	template <typename t, typename = void>
	struct has_can_cast_shadow {
		static constexpr auto value = true;
	};

	template <typename t>
	struct has_can_cast_shadow<t, std::void_t<decltype(t::can_cast_shadow_)>> {
		static constexpr auto value = t::can_cast_shadow_;
	};
}	// namespace mp

namespace components {
	class dynamic_mesh final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<dynamic_mesh>& desc);
	
		dynamic_mesh() = default;
	
		template <typename data_t>
		dynamic_mesh(data_t)
			:	simulation_params_{
						Vec3{ data_t::gravity_x_, data_t::gravity_y_, data_t::gravity_z_}
					,	default_max_time_step_
					,	default_min_energy_
					,	default_damping_
					,	data_t::mass_
					,	mp::has_enable_physics<data_t>::value
					,	mp::has_custom_gravity<data_t>::value
				}
			,	mesh_params_{ 
						data_t::geometry_file_path_.data()
					,	data_t::material_file_path_.data()
					,	data_t::view_distance_ratio_
					,	data_t::lod_ratio_
					,	mp::has_can_cast_shadow<data_t>::value
				}
			,	type_{ data_t::emesh_type_ }
		{}
	
		void set_simulation_params(const tls::utils::simulation_params& simulation_params)
		{
			simulation_params_ = simulation_params;
		}
	
		void set_mesh_params(const tls::utils::mesh_params& mesh_params)
		{
			mesh_params_ = mesh_params;
		}
	
		void set_type(tls::utils::dynamic_mesh_type type)
		{
			type_ = type;
		}
	
		void load_mesh();
	
	private:
		void Initialize() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
	
		void physicalize();
	
		static constexpr auto default_max_time_step_ = 0.002f;
		static constexpr auto default_min_energy_ = 0.04f;
		static constexpr auto default_damping_ = 0.1f;

		tls::utils::simulation_params simulation_params_{};
		tls::utils::mesh_params mesh_params_{};
		tls::utils::dynamic_mesh_type type_{ tls::utils::dynamic_mesh_type::Static };
		int32 slot_{ -1 };
	};
}	// namespace components

#endif // !DYNAMIC_MESH_H