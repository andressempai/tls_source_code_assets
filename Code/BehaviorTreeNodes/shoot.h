#ifndef SHOOT_BEHAVIOR_TREE_NODE_H
#define SHOOT_BEHAVIOR_TREE_NODE_H

#include <CryAISystem/BehaviorTree/Action.h>

namespace BehaviorTree {
	class shoot final : public Action {
	public:
		struct RuntimeData {};
	
	private:
		LoadResult LoadFromXml(const XmlNodeRef& xml, const LoadContext& context, const bool isLoadingFromEditor) override;

#ifdef USING_BEHAVIOR_TREE_XML_DESCRIPTION_CREATION
		XmlNodeRef CreateXmlDescription() override;
#endif	// USING_BEHAVIOR_TREE_XML_DESCRIPTION_CREATION

#ifdef USING_BEHAVIOR_TREE_SERIALIZATION
		void Serialize(Serialization::IArchive& archive) override;
#endif	// USING_BEHAVIOR_TREE_SERIALIZATION

		Status Update(const UpdateContext& context) override;

		string attachment_name_{};
		f32 force_{};
	};
}

#endif // !SHOOT_BEHAVIOR_TREE_NODE_H