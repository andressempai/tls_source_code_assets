#ifndef SKELETAL_MESH_H
#define SKELETAL_MESH_H

#include "DevelopmentTools.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/ResourceTypes.h>

template <typename t, typename = void>
struct has_can_cast_shadow {
	static constexpr auto value = true;
};

template <typename t>
struct has_can_cast_shadow<t, std::void_t<decltype(t::can_cast_shadow_)>> {
	static constexpr auto value = t::can_cast_shadow_;
};

namespace components {
	class skeletal_mesh final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<skeletal_mesh>& desc);
	
		template <typename data_t>
		void reset_with()
		{
			character_file_path_ = data_t::character_file_path_.data();
			current_character_file_path_ = data_t::character_file_path_.data();
			material_file_path_ = data_t::material_file_path_.data();
			current_material_file_path_ = data_t::material_file_path_.data();
			mass_ = data_t::mass_;
			can_cast_shadow_ = has_can_cast_shadow<data_t>::value;
	
			const auto transform_offset = Matrix34::Create(
						Vec3(data_t::mesh_scale_x_, data_t::mesh_scale_y_, data_t::mesh_scale_z_)
					,	Quat::CreateRotationZ(data_t::mesh_rotation_angle_z_)
					,	Vec3(data_t::mesh_position_x_, data_t::mesh_position_y_, data_t::mesh_position_z_)
			);
	
			DevelopmentTools::create_character(*m_pEntity, slot_, current_character_file_path_);
			DevelopmentTools::load_material(*m_pEntity, slot_, current_material_file_path_);
			SetTransformMatrix(transform_offset);
			update_shadow_flags();
			physicalize();
		}
	
		void release_character();
	
	private:
		void Initialize() override;
		void OnShutDown() override;
		Cry::Entity::EventFlags GetEventMask() const override;
		void ProcessEvent(const SEntityEvent& event) override;
	
		void update_shadow_flags();
		void unphysicalize();
		void physicalize();
		
		Schematyc::CharacterFileName character_file_path_{};
		Schematyc::CharacterFileName current_character_file_path_{};
		Schematyc::MaterialFileName material_file_path_{};
		Schematyc::MaterialFileName current_material_file_path_{};

		f32 mass_{ 90.0f };
		int32 slot_{ -1 };
		bool can_cast_shadow_{ true };
	};
}	// namespace components

#endif // !SKELETAL_MESH_H