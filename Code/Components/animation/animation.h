#ifndef ANIMATION_H
#define ANIMATION_H

#include "DevelopmentTools.h"
#include "Utils/meta_programming.h"

#include <CryEntitySystem/IEntityComponent.h>

class user_code_animation_wrapper {
public:
	user_code_animation_wrapper() = default;

	template <typename object_t>
	user_code_animation_wrapper(object_t&& object)
		:	pimpl_{ std::make_unique<user_code_model<object_t>>(std::forward<object_t>(object)) }
	{}

	template <typename object_t>
	user_code_animation_wrapper& operator=(object_t&& object)
	{
		pimpl_ = std::make_unique<user_code_model<object_t>>(std::forward<object_t>(object));
		return *this;
	}

	template <typename user_code_t>
	const user_code_t& user_code() const
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		return *(static_cast<const user_code_t*>(pimpl_->user_code()));
	}

	void initialize(IEntity** entity, const SControllerDef** controller_definition, IActionController** action_controller)
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		pimpl_->initialize(entity, controller_definition, action_controller);
	}

	void subscribe_to_game_events()
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		pimpl_->subscribe_to_game_events();
	}

	void unsubscribe_to_game_events()
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		pimpl_->unsubscribe_to_game_events();
	}

	void process_event(const SEntityEvent& event)
	{
		CRY_ASSERT(pimpl_, "User code animation wrapper is not initialized");
		pimpl_->process_event(event);
	}

private:
	struct user_code_concept {
		virtual ~user_code_concept() = default;

		virtual const void* user_code() const = 0;
		virtual void initialize(IEntity**, const SControllerDef**, IActionController**) = 0;
		virtual void subscribe_to_game_events() = 0;
		virtual void unsubscribe_to_game_events() = 0;
		virtual void process_event(const SEntityEvent&) = 0;
	};

	template <typename user_code_t>
	struct user_code_model final : user_code_concept {
		template <typename object_t>
		user_code_model(object_t&& object) : object_{ std::forward<object_t>(object) } {}

		const void* user_code() const override
		{
			return &object_;
		}

		void initialize(
				IEntity** entity
			,	const SControllerDef** controller_definition
			,	IActionController** action_controller
		) override
		{
			object_.initialize(entity, controller_definition, action_controller);
		}

		void subscribe_to_game_events() override
		{
			object_.subscribe_to_game_events();
		}

		void unsubscribe_to_game_events() override
		{
			object_.unsubscribe_to_game_events();
		}

		void process_event(const SEntityEvent& event) override
		{
			object_.process_event(event);
		}

		std::remove_reference_t<user_code_t> object_;
	};

	std::unique_ptr<user_code_concept> pimpl_{};
};

namespace components {
	class animation final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<animation>& desc);
	
		template <typename user_code_t>
		const user_code_t& user_code() const
		{
			return user_code_.user_code<user_code_t>();
		}
	
		template <typename data_t, typename object_t>
		void reset_with(object_t&& object)
		{
			using namespace DevelopmentTools;
	
			controller_definition_ = load_controller_definition(data_t::controller_definition_file_path_.data());
			CRY_ASSERT(controller_definition_, "Controller Definition File Path doesn't Correct");
	
			animation_database_ = load_animation_data_base(data_t::animation_data_base_file_path_.data());
			CRY_ASSERT(animation_database_, "Animation Database File Path doesn't Correct");
	
			animation_context_ = create_animation_context(*controller_definition_);
			action_controller_ = create_action_controller(m_pEntity, *animation_context_);
	
			for (auto scope_context : data_t::scope_contexts_) {
				const auto scope_context_id = find_scope_context(*controller_definition_, scope_context);
				action_controller_->SetScopeContext(
						scope_context_id
					,	*m_pEntity
					,	get_character_from_entity(*m_pEntity, 0)
					,	animation_database_
				);
			}
	
			drive_motion_by_animation(*m_pEntity, 0, data_t::animation_drive_motion_);
	
			user_code_ = std::forward<object_t>(object);
			user_code_.initialize(&m_pEntity, &controller_definition_, &action_controller_);
			user_code_.subscribe_to_game_events();
		}
	
		void release_mannequin()
		{
			OnShutDown();
			user_code_.unsubscribe_to_game_events();
		}
	
	private:
		void OnShutDown() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
	
		user_code_animation_wrapper user_code_{};
		const SControllerDef* controller_definition_{};
		const IAnimationDatabase* animation_database_{};
		std::unique_ptr<SAnimationContext> animation_context_{};
		IActionController* action_controller_{};
	};
}	// namespace components

#endif // !ANIMATION_H