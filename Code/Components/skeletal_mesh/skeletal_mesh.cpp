#include "skeletal_mesh.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>

void register_skeletal_mesh_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::skeletal_mesh));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_skeletal_mesh_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<skeletal_mesh>& desc)
	{
		desc.SetGUID("{A54EE02E-DD5A-4034-8378-777C4119E134}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("skeletalmeshcomponent"));
		desc.SetLabel("Skeletal Mesh");
		desc.SetDescription("Initialize Character Instance inside Entity");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::Transform });
		desc.AddMember(
				&skeletal_mesh::character_file_path_
			,	'char'
			,	"CharacterFile"
			,	"Character File"
			,	"The file path to the character file"
			,	Schematyc::CharacterFileName{}
		);

		desc.AddMember(
				&skeletal_mesh::material_file_path_
			,	'mat'
			,	"MaterialFile"
			,	"Material File"
			,	"The file path to the material file"
			,	Schematyc::MaterialFileName{}
		);

		desc.AddMember(
				&skeletal_mesh::can_cast_shadow_
			,	'ccsh'
			,	"cancastshadow"
			,	"Can Cast Shadow"
			,	"Can this entity cast shadow"
			,	true
		);
	}

	void skeletal_mesh::release_character()
	{
		DevelopmentTools::remove_character(*m_pEntity, slot_);
		unphysicalize();
	}

	void skeletal_mesh::Initialize()
	{
		slot_ = GetOrMakeEntitySlotId();
		DevelopmentTools::add_entity_extended_flags(*m_pEntity, ENTITY_FLAG_EXTENDED_IGNORED_IN_NAVMESH_GENERATION);
	}

	void skeletal_mesh::OnShutDown()
	{
		release_character();
	}

	Cry::Entity::EventFlags skeletal_mesh::GetEventMask() const
	{
		return
				Cry::Entity::EEvent::EditorPropertyChanged
#ifndef RELEASE
			|	Cry::Entity::EEvent::Reset
#endif // !RELEASE
			;
	}

	void skeletal_mesh::ProcessEvent(const SEntityEvent& event)
	{
		switch (event.event) {
		case Cry::Entity::EEvent::EditorPropertyChanged:
		{
			if (not character_file_path_.value.empty() and character_file_path_ != current_character_file_path_) {
				current_character_file_path_ = character_file_path_;
				DevelopmentTools::create_character(*m_pEntity, slot_, current_character_file_path_);
			}

			if (not material_file_path_.value.empty() and material_file_path_ != current_material_file_path_) {
				current_material_file_path_ = material_file_path_;
				DevelopmentTools::load_material(*m_pEntity, slot_, current_material_file_path_);
			}

			update_shadow_flags();
			unphysicalize();
			physicalize();
		}
		break;

#ifndef RELEASE
		case Cry::Entity::EEvent::Reset:
		{
			if (event.nParam[0] == 0)
				OnShutDown();
		}
		break;
#endif // !RELEASE
		}
	}

	void skeletal_mesh::update_shadow_flags()
	{
		if (can_cast_shadow_)
			DevelopmentTools::add_entity_flags(*m_pEntity, ENTITY_FLAG_CASTSHADOW | ENTITY_FLAG_DYNAMIC_DISTANCE_SHADOWS);
	}

	void skeletal_mesh::unphysicalize()
	{
		DevelopmentTools::destroy_physics(*m_pEntity, slot_);
	}

	void skeletal_mesh::physicalize()
	{
		SEntityPhysicalizeParams params{};
		params.type = PE_STATIC;
		params.nSlot = slot_;
		params.mass = mass_;
		DevelopmentTools::create_physics(*m_pEntity, params);

		pe_simulation_params sim_params{};
		sim_params.maxTimeStep = 0.02f;
		sim_params.minEnergy = 0.004f;
		sim_params.mass = mass_;

		auto collision_class_params = DevelopmentTools::get_physics_params<pe_params_collision_class>(*m_pEntity);
		collision_class_params.collisionClassOR.ignore = collision_class_living;
		DevelopmentTools::add_complemetary_physics_params(*m_pEntity, sim_params, collision_class_params);
	}
}	// namespace components