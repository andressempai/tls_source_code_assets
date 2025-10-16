#include "shoot.h"
#include "Components/fireball/fireball.h"
#include "systems/event_system.h"
#include "DevelopmentTools.h"

namespace BehaviorTree {
	LoadResult shoot::LoadFromXml(const XmlNodeRef& xml, const LoadContext& context, const bool isLoadingFromEditor)
	{
		attachment_name_ = xml->getAttr("attachmentname");
		xml->getAttr("force", force_);

		return Action::LoadFromXml(xml, context, isLoadingFromEditor);
	}

#ifdef USING_BEHAVIOR_TREE_XML_DESCRIPTION_CREATION
	XmlNodeRef shoot::CreateXmlDescription()
	{
		auto xml = Action::CreateXmlDescription();
		xml->setTag("Shoot");
		xml->setAttr("attachmentname", attachment_name_);
		xml->setAttr("force", force_);

		return xml;
	}
#endif	// USING_BEHAVIOR_TREE_XML_DESCRIPTION_CREATION

#ifdef USING_BEHAVIOR_TREE_SERIALIZATION
	void shoot::Serialize(Serialization::IArchive& archive)
	{
		Action::Serialize(archive);

		archive(attachment_name_, "attachmentname", "^Attachment Name");
		archive.doc("Attachment Name to Spawn the Projectile on that Attachment Position");

		archive(force_, "force", "^Force");
		archive.doc("Shoot Force");
	}
#endif	// USING_BEHAVIOR_TREE_SERIALIZATION

	Status shoot::Update(const UpdateContext& context)
	{
		tls::systems::boomer_shooter_event_system_t::instance().send<shoot_event>(context.entityId);

		const auto character = DevelopmentTools::get_character_from_entity(context.entity, 0);
		CRY_ASSERT(character, "Entity has no valid Character on Slot 0");

		const auto attachment_manager = DevelopmentTools::make_ptr(character->GetIAttachmentManager());
		const auto attachment = DevelopmentTools::make_ptr(attachment_manager->GetInterfaceByName(attachment_name_.c_str()));
		CRY_ASSERT(attachment, "Character has no valid Attachment with the given name");

		auto spawn_params = SEntitySpawnParams{};
		spawn_params.sName = "fireball";
		spawn_params.vPosition = attachment->GetAttWorldAbsolute().GetColumn3();
		const auto fireball = DevelopmentTools::create_entity(spawn_params);

		DevelopmentTools::create_component_to_entity<components::fireball>(*fireball);

		const auto target_id = DevelopmentTools::get_value_from_blackboard<EntityId>("enemy_id", context.blackboard);
		const auto target = DevelopmentTools::search_entity_by_id(target_id);
		const auto target_pos = target->GetWorldPos();
		const auto entity_pos = context.entity.GetWorldPos();
		const auto impulse_point = DevelopmentTools::make_zero_vector3();
		const auto direction = (target_pos - entity_pos).normalized() * force_;
		DevelopmentTools::impulse_entity_by_physics(*fireball, impulse_point, direction);

		return Success;
	}
}	// namespace BehaviorTree