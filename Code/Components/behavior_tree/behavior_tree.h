#ifndef BEHAVIOR_TREE_H
#define BEHAVIOR_TREE_H

#include "BlackboardKeys/BlackboardKeys.h"
#include "Utils/meta_programming.h"
#include "DevelopmentTools.h"

#include <CryEntitySystem/IEntityComponent.h>

template <typename blackboard_variable_t>
void initialize_blackboard_variables_impl(IEntity& entity)
{
	if (const auto blackboard = DevelopmentTools::get_blackboard(entity.GetId()))
		blackboard->SetVariable(blackboard_variable_t::name_.data(), blackboard_variable_t::default_value_);
}

template <template <typename...> typename type_list_like_t, typename... blackboard_variable_t>
void initialize_blackboard_variables(IEntity& entity, type_list_like_t<blackboard_variable_t...>)
{
	(initialize_blackboard_variables_impl<blackboard_variable_t>(entity), ...);
}

namespace components {
	class behavior_tree final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<behavior_tree>& desc);
	
		template <typename data_t>
		void reset_with()
		{
			using namespace DevelopmentTools;
	
			const auto is_running = start_behavior_tree_in_entity(*m_pEntity, data_t::behavior_tree_name_);
	
			using BlackboardVariables = mp::type_list<
					BlackboardKey::EnemyIdBlackboardKey
				,	BlackboardKey::IsInAttackRangeBlackboardKey
				,	BlackboardKey::CooldownCompletedBlackboardKey
				,	BlackboardKey::CanSearchBlackboardKey
				,	BlackboardKey::IsStunnedBlackboardKey
			>;
			initialize_blackboard_variables(*m_pEntity, BlackboardVariables{});
	
			if (const auto blackboard = get_blackboard(GetEntityId()))
				if (const auto male_arms = search_entity_by_name("male_arms"))
					set_value_in_blackboard("enemy_id", *blackboard, male_arms->GetId());
		}
	
		void stop_behavior_tree();
	
	private:
		void OnShutDown() override;

#ifndef RELEASE
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
#endif // !RELEASE
	};
}	// namespace components

#endif // !BEHAVIOR_TREE_H