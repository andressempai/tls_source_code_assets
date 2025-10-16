#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include "Utils/meta_programming.h"
#include "DevelopmentTools.h"

#include <CryEntitySystem/IEntityComponent.h>

enum struct user_interface_state : uint8 {
		visible
	,	hidden
};

static void ReflectType(Schematyc::CTypeDesc<user_interface_state>& desc)
{
	desc.SetGUID("{85251125-DA14-4E82-849F-C5F1F15828C5}"_cry_guid);
	desc.SetName(Schematyc::CTypeName{ "userinterfacestate" });
	desc.SetLabel("User Interface State");
	desc.AddConstant(user_interface_state::visible, "visible", "Visible");
	desc.AddConstant(user_interface_state::hidden, "hidden", "Hidden");
}

template <typename user_interface_t, typename = void>
struct has_user_interface_state {
	static constexpr auto value = user_interface_state::visible;
};

template <typename user_interface_t>
struct has_user_interface_state<user_interface_t, std::void_t<decltype(user_interface_t::user_interface_state_)>> {
	static constexpr auto value = user_interface_t::user_interface_state_;
};

template <
		typename data_t
	,	typename reflection_data_t
	,	typename game_event_list_t
	,	typename ui_event_listener_list_t
	,	typename complementary_code_list_t
>
class UserInterface final : public IEntityComponent {
	using game_event_tuple = mp::transform_to_type_list_like_t<game_event_list_t, std::tuple>;
	using ui_event_listener_tuple = mp::transform_to_type_list_like_t<ui_event_listener_list_t, std::tuple>;
	using complementary_code_tuple = mp::transform_to_type_list_like_t<complementary_code_list_t, std::tuple>;

public:
	static void register_component(Schematyc::CEnvRegistrationScope& scope)
	{
		scope.Register(Schematyc::EnvComponent::template MakeShared<UserInterface>(SCHEMATYC_SOURCE_FILE_INFO));
	}

	static void ReflectType(Schematyc::CTypeDesc<UserInterface>& desc)
	{
		desc.SetGUID(reflection_data_t::guid);
		desc.SetEditorCategory(reflection_data_t::category.data());
		desc.SetName(Schematyc::CTypeName(reflection_data_t::name.data()));
		desc.SetLabel(reflection_data_t::label.data());
		desc.SetDescription(reflection_data_t::description.data());
		desc.AddMember(
				&UserInterface::state_
			,	'uist'
			,	"state"
			,	"State"
			,	"User Interface's State"
			,	user_interface_state::visible
		);
	}

	void show_ui_element()
	{
		if (ui_element_)
			DevelopmentTools::set_ui_element_visible(*ui_element_, true);
	}

	void hide_ui_element()
	{
		if (ui_element_)
			DevelopmentTools::set_ui_element_visible(*ui_element_, false);
	}

	bool is_ui_element_visible() const
	{
		return ui_element_ and DevelopmentTools::is_ui_element_visible(*ui_element_);
	}

private:
	void Initialize() override
	{
		std::apply([this](auto&&... event) { (event.subcribe_to_event(GetEntityId()), ...); }, events_);

		auto add_as_ui_element_event_listener = [this](auto&&... event_listener)
		{
			(ui_element_->AddEventListener(std::addressof(event_listener), event_listener.event_name_.data()), ...);
		};
		std::apply(add_as_ui_element_event_listener, ui_element_event_listeners_);

		if (state_ == UserInterfaceState::visible)
			show_ui_element();
	}

	void OnShutDown() override
	{
		std::apply([this](auto&&... event) { (event.unscribe_to_event(GetEntityId()), ...); }, events_);
		auto remove_as_ui_element_event_listener = [this](auto&&... event_listener)
		{
			(ui_element_->RemoveEventListener(std::addressof(event_listener)), ...);
		};
		std::apply(remove_as_ui_element_event_listener, ui_element_event_listeners_);

		hide_ui_element();
	}

	Cry::Entity::EventFlags GetEventMask() const override
	{
		return
				Cry::Entity::EEvent::EditorPropertyChanged
			|	get_mask_from_component_complementary_code_list(complementary_code_list_t{});
	}

	void ProcessEvent(const SEntityEvent& event) override
	{
		if (event.event == Cry::Entity::EEvent::EditorPropertyChanged) {
			if (state_ == user_interface_state::visible)
				show_ui_element();
			else
				hide_ui_element();
		}

		process_component_complementary_code(event, complementary_code_list_t{});
	}

	template <template <typename...> typename type_list_like_t, typename... code_t>
	void process_component_complementary_code(const SEntityEvent& event, type_list_like_t<code_t...>)
	{
		if (not mp::is_empty_v<type_list_like_t<code_t...>>)
			(process_component_complementary_code_impl<code_t>(event), ...);
	}

	template <typename code_t>
	void process_component_complementary_code_impl(const SEntityEvent& event)
	{
		auto& complementary_code = std::get<code_t>(component_complementary_code_);
		complementary_code.process_event(event);
	}

	template <template <typename...> typename type_list_like_t, typename... element_t>
	static constexpr auto initialize_tuple(ObjectPointer<IUIElement> ui_element, type_list_like_t<element_t...>)
	{
		return std::make_tuple(element_t{ *ui_element }...);
	}

	template <template <typename...> typename type_list_like_t, typename... code_t>
	static constexpr auto get_mask_from_component_complementary_code_list(type_list_like_t<code_t...>)
	{
		if constexpr (not mp::is_empty_v<type_list_like_t<code_t...>>)
			return (code_t::event_to_listen | ...);
		else
			return static_cast<Cry::Entity::EEvent>(0);
	}

	ObjectPointer<IUIElement> ui_element_{ DevelopmentTools::get_ui_element(data_t::ui_element_name_.data()) };
	game_event_tuple events_{ initialize_tuple(ui_element_, game_event_list_t{}) };
	ui_event_listener_tuple ui_element_event_listeners_{};
	complementary_code_tuple component_complementary_code_{ initialize_tuple(ui_element_, complementary_code_list_t{}) };
	user_interface_state state_{ has_user_interface_state<data_t>::value };
};

#endif // !USER_INTERFACE_H