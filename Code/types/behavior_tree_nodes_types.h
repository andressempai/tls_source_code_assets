#ifndef BEHAVIOR_TREE_NODES_TYPES_H
#define BEHAVIOR_TREE_NODES_TYPES_H

#include "BehaviorTreeNodes/CompareKeyWithValue.h"
#include "Datas/BehaviorTreeNodesDatas.h"

namespace BehaviorTree {
	using CompareKeyWithValueEntityId = CompareKeyWithValue<EntityId, CompareKeyWithValueEntityIdData>;
	using CompareKeyWithValueBool = CompareKeyWithValue<bool, CompareKeyWithValueBoolData>;
}	// namespace BehaviorTree

#endif // !BEHAVIOR_TREE_NODES_TYPES_H