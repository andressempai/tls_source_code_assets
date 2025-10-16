#include "enemy_system.h"
#include "systems/event_system.h"
#include "DevelopmentTools.h"

namespace systems {
	auto enemy_system::make_entity_pair(ObjectPointer<IEntity> parent, ObjectPointer<IEntity> child) -> entity_pair
	{
		return std::make_pair(parent, child);
	}

	auto enemy_system::initialize(std::size_t size) -> void
	{
		for (auto i = 0; i < size; ++i) {
			auto parent_spawn_params = SEntitySpawnParams{};
			parent_spawn_params.nFlags = ENTITY_FLAG_UPDATE_HIDDEN;
			const auto parent_entity = DevelopmentTools::create_entity(parent_spawn_params);

			auto child_spawn_params = SEntitySpawnParams{};
			child_spawn_params.nFlags = ENTITY_FLAG_UPDATE_HIDDEN;
			const auto child_entity = DevelopmentTools::create_entity(child_spawn_params);

			tls::systems::boomer_shooter_event_system_t::instance().add_entity(parent_entity->GetId());
			tls::systems::boomer_shooter_event_system_t::instance().add_entity(child_entity->GetId());

			recycle(make_entity_pair(parent_entity, child_entity));
		}
	}

	auto enemy_system::create_enemy(SEntitySpawnParams& spawn_params) -> entity_pair
	{
		if (next_avaible_position_ == begin(character_instances_)) {
			spawn_params.nFlags = ENTITY_FLAG_UPDATE_HIDDEN;
			const auto parent_entity = DevelopmentTools::create_entity(spawn_params);

			auto child_spawn_params = SEntitySpawnParams{};
			child_spawn_params.nFlags = ENTITY_FLAG_UPDATE_HIDDEN;
			child_spawn_params.pParent = parent_entity;
			child_spawn_params.attachmentParams = IEntity::EAttachmentFlags::ATTACHMENT_KEEP_TRANSFORMATION;
			const auto child_entity = DevelopmentTools::create_entity(child_spawn_params);

			tls::systems::boomer_shooter_event_system_t::instance().add_entity(parent_entity->GetId());
			tls::systems::boomer_shooter_event_system_t::instance().add_entity(child_entity->GetId());

			return make_entity_pair(parent_entity, child_entity);
		}

		const auto entity_pair = *std::prev(next_avaible_position_);
		entity_pair.first->SetWorldTM(
			Matrix34::Create(
					DevelopmentTools::make_unit_vector3()
				,	spawn_params.qRotation
				,	spawn_params.vPosition
			)
		);

		entity_pair.first->Invisible(false);
		entity_pair.second->Invisible(false);

		--next_avaible_position_;

		return entity_pair;
	}

	auto enemy_system::recycle(const entity_pair& entity_pair) -> void
	{
		CRY_ASSERT(next_avaible_position_ != end(character_instances_), "No Space Avaible");

		entity_pair.first->SetWorldTM(IDENTITY);
		entity_pair.second->SetWorldTM(IDENTITY);

		DevelopmentTools::attach_child_to_entity(*entity_pair.second, *entity_pair.first);

		entity_pair.first->Invisible(true);
		entity_pair.second->Invisible(true);

		*next_avaible_position_ = entity_pair;
		++next_avaible_position_;
	}
}	// namespace systems