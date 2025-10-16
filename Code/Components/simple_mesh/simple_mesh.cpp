#include "simple_mesh.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>

void register_simple_mesh_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::simple_mesh));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_simple_mesh_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<simple_mesh>& desc)
	{
		desc.SetGUID("{EFB56C1D-29E0-4A58-A16E-8A0CF4ABA2C7}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("simplemeshcomponent"));
		desc.SetLabel("Simple Mesh");
		desc.SetDescription("Add a basic Mesh to Entity");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::Transform });
		desc.AddMember(
				&simple_mesh::mesh_params_
			,	'dmmp'
			,	"meshparams"
			,	"Mesh Params"
			,	"Mesh Params"
			,	tls::utils::mesh_params{}
		);
	}

	void simple_mesh::Initialize()
	{
		if (mesh_params_.geometry_file_path_.value.empty())
			return;

		const auto slot = GetOrMakeEntitySlotId();

		DevelopmentTools::load_geometry(*m_pEntity, slot, mesh_params_.geometry_file_path_);
		DevelopmentTools::set_shadow_casting(*m_pEntity, mesh_params_.can_cast_shadow_);

		if (const auto render_node = DevelopmentTools::get_render_node(*m_pEntity, slot)) {
			render_node->SetLodRatio(mesh_params_.lod_ratio_.value);
			render_node->SetViewDistRatio(mesh_params_.view_distance_ratio_.value);
			m_pEntity->AddFlags(ENTITY_FLAG_CUSTOM_VIEWDIST_RATIO);
		}

		if (mesh_params_.material_file_path_.value.empty())
			return;

		DevelopmentTools::load_material(*m_pEntity, slot, mesh_params_.material_file_path_);
	}

	void simple_mesh::ProcessEvent(const SEntityEvent& event)
	{
		Initialize();
	}

	Cry::Entity::EventFlags simple_mesh::GetEventMask() const
	{
		return Cry::Entity::EEvent::EditorPropertyChanged;
	}
}	// namespace components