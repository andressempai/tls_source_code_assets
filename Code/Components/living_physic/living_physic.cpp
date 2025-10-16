#include "living_physic.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

namespace components {
	void register_living_physic_component(Schematyc::IEnvRegistrar& registrar)
	{
		registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(living_physics));
	}
	
	CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_living_physic_component)
	
	void ReflectType(Schematyc::CTypeDesc<living_physics>& desc)
	{
		desc.SetGUID("{2EBF40E2-D604-428D-AD97-02B582CCAD6A}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("livingphysiccomponent"));
		desc.SetLabel("Living Physic");
		desc.SetDescription("Physical Entity for Living type Entities");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::Transform });
		desc.AddMember(
				&living_physics::dimensions_
			,	'dime'
			,	"dimensions"
			,	"Dimensions"
			,	"Character Dimensions"
			,	tls::utils::character_dimensions{}
		);
	
		desc.AddMember(
				&living_physics::dynamics_
			,	'dyna'
			,	"dynamics"
			,	"Dynamics"
			,	"Character Dynamics"
			,	tls::utils::character_dynamics{}
		);
	}
	
	void living_physics::release_physical_entity()
	{
		DevelopmentTools::destroy_physics(*m_pEntity, slot_);
	}
	
	void living_physics::Initialize()
	{
		slot_ = GetOrMakeEntitySlotId();
		release_physical_entity();
		physicalize();
	}
	
	void living_physics::OnShutDown()
	{
		release_physical_entity();
	}
	
	Cry::Entity::EventFlags living_physics::GetEventMask() const
	{
		return
				Cry::Entity::EEvent::EditorPropertyChanged
#ifndef RELEASE
			|	Cry::Entity::EEvent::Reset
#endif // !RELEASE
			;
	}
	
	void living_physics::ProcessEvent(const SEntityEvent& event)
	{
		switch (event.event) {
		case Cry::Entity::EEvent::EditorPropertyChanged:
		{
			release_physical_entity();
			physicalize();
		}
		break;

#ifndef RELEASE
		case Cry::Entity::EEvent::Reset:
		{
			if (event.nParam[0] == 0)
				release_physical_entity();
		}
		break;
#endif // !RELEASE
		}
	}
	
	void living_physics::physicalize()
	{
		auto dimensions = static_cast<pe_player_dimensions>(dimensions_);
		auto dynamics = static_cast<pe_player_dynamics>(dynamics_);
	
		auto physicalize_params = SEntityPhysicalizeParams{};
		physicalize_params.type = PE_LIVING;
		physicalize_params.nSlot = slot_;
		physicalize_params.mass = dynamics.mass;
		physicalize_params.nLod = 1;
		physicalize_params.pPlayerDimensions = &dimensions;
		physicalize_params.pPlayerDynamics = &dynamics;
		physicalize_params.nFlagsOR = [this]
		{
			int flag = pef_monitor_poststep;
	
			if (dynamics_.can_use_custom_gravity_)
				flag |= pef_ignore_areas;
	
			return flag;
		}();
	
		DevelopmentTools::create_physics(*m_pEntity, physicalize_params);
	}
	
#ifndef RELEASE
	void living_physics::Render(const IEntity& entity, const IEntityComponent& component, SEntityPreviewContext& context) const
	{
		if (const auto physical_entity = DevelopmentTools::get_physics_from_entity(entity)) {
			pe_params_part part_params{};
			part_params.ipart = 0;
	
			physical_entity->GetParams(&part_params);
	
			const auto& transform_matrix = entity.GetWorldTM();
			
			geom_world_data geom_data{};
			geom_data.R = Matrix33{ Quat(transform_matrix) * part_params.q };
			geom_data.scale = transform_matrix.GetUniformScale() * part_params.scale;
			geom_data.offset = transform_matrix.GetTranslation() + transform_matrix.TransformVector(part_params.pos);
	
			gEnv->pSystem->GetIPhysRenderer()->DrawGeometry(
					part_params.pPhysGeom->pGeom
				,	&geom_data
				,	-1
				,	0
				,	ZERO
				,	context.debugDrawInfo.color
			);
		}
	}
#endif // !RELEASE
}	// namespace components