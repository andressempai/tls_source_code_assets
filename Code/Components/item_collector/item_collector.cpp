#include "item_collector.h"
#include "systems/event_system.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

void register_item_collector_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::item_collector));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_item_collector_component);

namespace components {
	void ReflectType(Schematyc::CTypeDesc<item_collector>& desc)
	{
		desc.SetGUID("{0368A991-D7F0-4D46-8360-17EE33834176}"_cry_guid);
		desc.SetEditorCategory("Game Components");
		desc.SetName(Schematyc::CTypeName("itemcollectorcomponent"));
		desc.SetLabel("Item Collector");
		desc.SetDescription("Allow Entity to collect entities inside world");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::Transform });
		desc.AddMember(
				&item_collector::size_
			,	'size'
			,	"triggersize"
			,	"Trigger Size"
			,	"Size for the trigger Entity"
			,	DevelopmentTools::make_unit_vector3()
		);
	}

	void item_collector::Initialize()
	{
		SetTransformMatrix(Matrix34::CreateTranslationMat(DevelopmentTools::make_vector3(0.0f, 0.0f, size_.z * 0.5f)));

		trigger_ = m_pEntity->GetOrCreateComponent<IEntityTriggerComponent>();
		trigger_->SetTriggerBounds(DevelopmentTools::create_transformed_aabb(GetTransformMatrix(), size_));
	}

	void item_collector::ProcessEvent(const SEntityEvent& event)
	{
		switch (event.event) {
		case Cry::Entity::EEvent::EditorPropertyChanged:
		{
			trigger_->SetTriggerBounds(DevelopmentTools::create_transformed_aabb(GetTransformMatrix(), size_));
		}
		break;

		case Cry::Entity::EEvent::EntityEnteredThisArea:
		{
#ifndef RELEASE
			if (gEnv->IsEditing())
				break;
#endif // !RELEASE

			if (m_pEntity->IsGarbage())
				break;

			auto& event_system = tls::systems::boomer_shooter_event_system_t::instance();
			const auto item = DevelopmentTools::search_entity_by_id(static_cast<EntityId>(event.nParam[0]));
			if (const auto child = DevelopmentTools::get_child(*m_pEntity))
				if (event_system.check_if_the_entity_is_already_registered(item->GetId()))
					event_system.send<collection_event>(item->GetId(), *child);
		}
		break;
		}
	}

	Cry::Entity::EventFlags item_collector::GetEventMask() const
	{
		return Cry::Entity::EEvent::EditorPropertyChanged | Cry::Entity::EEvent::EntityEnteredThisArea;
	}

#ifndef RELEASE
	IEntityComponentPreviewer* item_collector::GetPreviewer()
	{
		return this;
	}

	void item_collector::Render(const IEntity& entity, const IEntityComponent& component, SEntityPreviewContext& context) const
	{
		gEnv->pRenderer->GetIRenderAuxGeom()->DrawAABB(
				DevelopmentTools::create_transformed_aabb(component.GetTransformMatrix(), size_)
			,	entity.GetWorldTM()
			,	false
			,	Col_Red
			,	eBBD_Faceted
		);
	}
#endif // !RELEASE
}	// namespace components