#include "dynamic_mesh.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>

void register_dynamic_mesh_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::dynamic_mesh));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_dynamic_mesh_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<dynamic_mesh>& desc)
	{
		desc.SetGUID("{A04B3B3A-7464-472F-802C-1918AE313082}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("dynamicmeshcomponent"));
		desc.SetLabel("Dynamic Mesh");
		desc.SetDescription("Dynamic Mesh like Static and Rigid Body Objects");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::Transform });
		desc.AddMember(
				&dynamic_mesh::type_
			,	'dtyp'
			,	"dynamictype"
			,	"Dynamic Type"
			,	"Type of the Dynamic Mesh (Static or Rigid)"
			,	tls::utils::dynamic_mesh_type::Static
		);
	
		desc.AddMember(
				&dynamic_mesh::mesh_params_
			,	'dmmp'
			,	"meshparams"
			,	"Mesh Params"
			,	"Mesh Params"
			,	tls::utils::mesh_params{}
		);
	
		desc.AddMember(
				&dynamic_mesh::simulation_params_
			,	'dmsp'
			,	"simulationparams"
			,	"Simulation Params"
			,	"Simulation Params for this Dynamic Mesh"
			,	tls::utils::simulation_params{}
		);
	}
	
	void dynamic_mesh::Initialize()
	{
		slot_ = GetOrMakeEntitySlotId();
	
		load_mesh();
	}
	
	void dynamic_mesh::ProcessEvent(const SEntityEvent& event)
	{
		load_mesh();
	}
	
	Cry::Entity::EventFlags dynamic_mesh::GetEventMask() const
	{
		return Cry::Entity::EEvent::EditorPropertyChanged;
	}
	
	void dynamic_mesh::physicalize()
	{
		DevelopmentTools::destroy_physics(*m_pEntity, slot_);
	
		auto physicalize_params = SEntityPhysicalizeParams{};
		physicalize_params.type = DevelopmentTools::get_underlying_value_from_enum(type_);
		physicalize_params.nSlot = slot_;
		physicalize_params.nFlagsOR = simulation_params_.use_custom_gravity_ ? pef_ignore_areas : 0;
		DevelopmentTools::create_physics(*m_pEntity, physicalize_params);
	
		auto simulation = static_cast<pe_simulation_params>(simulation_params_);
		DevelopmentTools::add_complemetary_physics_params(*m_pEntity, simulation);
	}
	
	void dynamic_mesh::load_mesh()
	{
		if (mesh_params_.geometry_file_path_.value.empty())
			return;
	
		DevelopmentTools::load_geometry(*m_pEntity, slot_, mesh_params_.geometry_file_path_);
		DevelopmentTools::set_shadow_casting(*m_pEntity, mesh_params_.can_cast_shadow_);
	
		if (simulation_params_.enable_physics_)
			physicalize();
	
		if (const auto render_node = DevelopmentTools::get_render_node(*m_pEntity, slot_)) {
			render_node->SetLodRatio(mesh_params_.lod_ratio_.value);
			render_node->SetViewDistRatio(mesh_params_.view_distance_ratio_.value);
			m_pEntity->AddFlags(ENTITY_FLAG_CUSTOM_VIEWDIST_RATIO);
		}
	
		if (mesh_params_.material_file_path_.value.empty())
			return;
	
		DevelopmentTools::load_material(*m_pEntity, slot_, mesh_params_.material_file_path_);
	}
}	// namespace components