#include "male_arms.h"
#include "Components/DVEntity.h"
#include "Components/living_physic/living_physic.h"
#include "Components/skeletal_mesh/skeletal_mesh.h"
#include "Components/animation/animation.h"
#include "Components/body/body.h"
#include "Components/item_collector/item_collector.h"
#include "Components/footstep/footstep.h"
#include "Components/weapon_holder/weapon_holder.h"
#include "Components/input/input.h"
#include "Components/actions/Look.h"
#include "Components/actions/locomotion.h"
#include "Components/actions/shoot.h"
#include "Components/actions/switch_weapon.h"
#include "Components/actions/pause_game.h"
#include "Components/actions/force_new_wave_begin.h"
#include "Types/inventory_types.h"
#include "EntityEventListeners/EntityAnimationEventListener.h"
#include "EntityEventListeners/EntityAttachEventListener.h"
#include "Datas/CharacterData.h"
#include "user_code/animation_user_code/player.h"
#include "user_code/body_user_code/player.h"
#include "Utils/all_weapon_list.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>
#include <CryMath/Cry_Camera.h>
#include <DefaultComponents/Audio/ListenerComponent.h>

void register_male_arms_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::male_arms));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_male_arms_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<male_arms>& desc)
	{
		desc.AddBase<Shooter>();
		desc.SetGUID("{6CE6094A-4F07-4EDC-A16C-6AB1F4653215}"_cry_guid);
		desc.SetEditorCategory("Characters");
		desc.SetName(Schematyc::CTypeName{ "malearmscomponent" });
		desc.SetLabel("Male Arms");
		desc.SetDescription("Male Arms Character");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::HiddenFromUser });
	}

	Shooter::ViewPoint male_arms::get_view_point() const
	{
		const auto camera_matrix = gEnv->pSystem->GetViewCamera().GetMatrix();
		return { camera_matrix.GetColumn3(), camera_matrix.GetColumn1() };
	}

	void male_arms::Initialize()
	{
		using MaleArmsMeshChildEventListener = mp::type_list<EntityEventListeners::EntityAttachEventListener>;
		using MaleArmsMeshComponentList = mp::type_list<
				components::skeletal_mesh
			,	components::body
			,	components::animation
			,	components::weapon_inventory
			,	components::weapon_holder
			,	tls::actions::shoot
			,	tls::actions::switch_weapon
		>;
		using PlayerMeshEntity = DVEntity<
				int
			,	mp::type_list<components::pistol_component>
			,	MaleArmsMeshChildEventListener
			,	MaleArmsMeshComponentList
			,	Data::male_arms
			,	ComponentData::player_entity_mesh
		>;

		using MaleArmsPhysicChild = mp::type_list<PlayerMeshEntity>;
		using MaleArmsPhysicChildEventListener = mp::type_list<EntityEventListeners::EntityAnimationEventListener>;
		using MaleArmsPhysicComponentList = mp::type_list<
				components::living_physics
			,	components::item_collector
			,	components::footstep
			,	components::input
			,	tls::actions::locomotion
			,	tls::actions::look
			,	tls::actions::pause_game
			,	tls::actions::force_new_wave_begin
			,	Cry::Audio::DefaultComponents::CListenerComponent
		>;
		using MaleArmsPhysicEntity = DVEntity<
				int
			,	MaleArmsPhysicChild
			,	MaleArmsPhysicChildEventListener
			,	MaleArmsPhysicComponentList
			,	Data::male_arms
			,	ComponentData::player_entity_physics
		>;

		m_pEntity->GetOrCreateComponentClass<MaleArmsPhysicEntity>();

		auto child = m_pEntity->GetChild(0);
		if (const auto skeletal_mesh_component = DevelopmentTools::get_component_from_entity<components::skeletal_mesh>(*child))
			skeletal_mesh_component->reset_with<Data::male_arms>();

		if (const auto animation_component = DevelopmentTools::get_component_from_entity<components::animation>(*child))
			animation_component->reset_with<Data::male_arms>(user_code::animation::player{});

		if (const auto body_component = DevelopmentTools::get_component_from_entity<components::body>(*child))
			body_component->reset_with<Data::male_arms>(user_code::body::player{});
	}
}	// namespace components