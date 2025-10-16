#include "MeleeAttack.h"
#include "EventSystem.h"

namespace BehaviorTree {
#ifdef USING_BEHAVIOR_TREE_XML_DESCRIPTION_CREATION
	XmlNodeRef MeleeAttack::CreateXmlDescription()
	{
		auto xml = Action::CreateXmlDescription();
		xml->setTag("MeleeAttack");

		return xml;
	}
#endif	// USING_BEHAVIOR_TREE_XML_DESCRIPTION_CREATION

	Status MeleeAttack::Update(const UpdateContext& context)
	{
		const auto target_id = DevelopmentTools::get_value_from_blackboard<EntityId>("enemy_id", context.blackboard);
		const auto target = DevelopmentTools::search_entity_by_id(target_id);
		BoomerShooterEventSystem::instance().send(context.entityId, MelleeAttackEvent{ *target });

		return Success;
	}
}	// namespace BehaviorTree