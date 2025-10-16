#ifndef TANIMATION_H
#define TANIMATION_H

#include "DevelopmentTools.h"
#include "Utils/meta_programming.h"

#include <CryEntitySystem/IEntityComponent.h>

template <
		typename data_t
	,	typename user_code_t
	,	typename game_event_list_t
	,	typename reflection_data_t
>
class TAnimation final : public IEntityComponent {
public:
	static void register_component(Schematyc::CEnvRegistrationScope& scope)
	{
		scope.Register(Schematyc::EnvComponent::template MakeShared<TAnimation>(SCHEMATYC_SOURCE_FILE_INFO));
	}

	static void ReflectType(Schematyc::CTypeDesc<TAnimation>& desc)
	{
		desc.SetGUID(reflection_data_t::guid);
		desc.SetEditorCategory(reflection_data_t::category.data());
		desc.SetName(Schematyc::CTypeName(reflection_data_t::name.data()));
		desc.SetLabel(reflection_data_t::label.data());
		desc.SetDescription(reflection_data_t::description.data());
	}

private:
	void Initialize() override
	{
		destroy_mannequin();
		initialize_mannequin();

		CRY_ASSERT(controller_definition_ and action_controller_);

		unsubscribe_all_event_from_component();
		subscribe_all_event_to_component();

		user_code_.initialize_animation(*controller_definition_, *action_controller_);
	}

	void OnShutDown() override
	{
		destroy_mannequin();
		unsubscribe_all_event_from_component();
	}

	void ProcessEvent(const SEntityEvent& event) override
	{
		switch (event.event) {
		case Cry::Entity::EEvent::EditorPropertyChanged:
		{
			Initialize();
		}
		break;

		case Cry::Entity::EEvent::Update:
		{
			if (action_controller_) {
				action_controller_->Update(event.fParam[0]);
				user_code_.update(*m_pEntity, *action_controller_);
			}
		}
		break;

		}
	}

	Cry::Entity::EventFlags GetEventMask() const override
	{
		return Cry::Entity::EEvent::EditorPropertyChanged | Cry::Entity::EEvent::Update;
	}

	void initialize_mannequin()
	{
		using namespace DevelopmentTools;

		destroy_mannequin();

		if (controller_definition_path_.empty() or animation_database_path_.empty())
			return;

		controller_definition_ = load_controller_definition(controller_definition_path_.data());
		if (not controller_definition_)
			return;

		animation_database_ = load_animation_data_base(animation_database_path_.data());
		if (not animation_database_)
			return;

		animation_context_ = create_animation_context(*controller_definition_);
		if (not animation_context_)
			return;

		action_controller_ = create_action_controller(m_pEntity, *animation_context_);
		if (not action_controller_)
			return;

		for (const auto& scope_context : scope_contexts_) {
			if (scope_context.empty())
				break;

			const auto scope_context_id = find_scope_context(*controller_definition_, scope_context.data());
			action_controller_->SetScopeContext(
					scope_context_id
				,	*m_pEntity
				,	get_character_from_entity(*m_pEntity, 0)
				,	animation_database_
			);
		}

		drive_motion_by_animation(*m_pEntity, 0, animation_drive_motion_);
	}

	void destroy_mannequin()
	{
		if (animation_context_)
			DevelopmentTools::destroy_animation_context(animation_context_);

		if (action_controller_)
			DevelopmentTools::destroy_action_controller(action_controller_);
	}

	void subscribe_all_event_to_component()
	{
		std::apply([this](auto&&... event)
		{
			(event.subcribe_to_event(GetEntityId(), *action_controller_, *controller_definition_), ...);
		}, events_);
	}

	void unsubscribe_all_event_from_component()
	{
		std::apply([this](auto&&... event) { (event.unscribe_to_event(GetEntityId()), ...); }, events_);
	}

	static constexpr auto try_initialize_user_code()
	{
		if constexpr (std::is_constructible_v<user_code_t, data_t>)
			return user_code_t{ data_t{} };
		else
			return user_code_t{};
	}

	template <template <typename...> typename type_list_like_t, typename... event_t>
	static constexpr auto initialize_event_tuple(user_code_t& user_code, type_list_like_t<event_t...>)
	{
		return std::make_tuple(event_t{ user_code }...);
	}

	user_code_t user_code_{ try_initialize_user_code() };
	mp::transform_to_type_list_like_t<game_event_list_t, std::tuple> events_{
		initialize_event_tuple(user_code_, game_event_list_t{})
	};

	std::array<std::string_view, data_t::scope_contexts_.size()> scope_contexts_{ data_t::scope_contexts_ };
	std::string_view controller_definition_path_{ data_t::controller_definition_file_path_ };
	std::string_view animation_database_path_{ data_t::animation_data_base_file_path_ };
	const SControllerDef* controller_definition_{};
	const IAnimationDatabase* animation_database_{};
	std::unique_ptr<SAnimationContext> animation_context_{};
	IActionController* action_controller_{};
	bool animation_drive_motion_{ data_t::animation_drive_motion_ };
};

#endif // !TANIMATION_H