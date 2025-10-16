#ifndef UI_SYSTEM_H
#define UI_SYSTEM_H

#include "containers/stack.h"
#include "UIListeners/ApplyChanges.h"
#include "UIListeners/ExitConfiguration.h"
#include "UIListeners/OpenConfiguration.h"
#include "UIListeners/QuitGameListener.h"
#include "UIListeners/ResetChanges.h"
#include "UIListeners/ResumeGameListener.h"
#include "UIListeners/RetryGameListener.h"
#include "UIListeners/ReturnMainMenuListener.h"
#include "UIListeners/StartGameListener.h"
#include "Utils/meta_programming.h"
#include "DevelopmentTools.h"

struct main_menu {
	using listener_list = mp::type_list<
			UIListeners::StartGameListener
		,	UIListeners::OpenConfiguration
		,	UIListeners::QuitGameListener
	>;
	static constexpr auto name = "main_menu"sv;
};

struct configuration_menu {
	using listener_list = mp::type_list<
			UIListeners::ExitConfiguration
		,	UIListeners::ApplyChanges
		,	UIListeners::ResetChanges
	>;
	static constexpr auto name = "configuration_menu"sv;
};

struct pause_menu {
	using listener_list = mp::type_list<
			UIListeners::ResumeGameListener
		,	UIListeners::OpenConfiguration
		,	UIListeners::ReturnMainMenuListener
		,	UIListeners::QuitGameListener
	>;
	static constexpr auto name = "pause_menu"sv;
};

struct dead_menu {
	using listener_list = mp::type_list<
			UIListeners::RetryGameListener
		,	UIListeners::ReturnMainMenuListener
		,	UIListeners::QuitGameListener
	>;
	static constexpr auto name = "dead_menu"sv;
};

struct player_hud {
	static constexpr auto name = "player_hud"sv;
};

struct reward_hud {
	static constexpr auto name = "reward_hud"sv;
};

template <typename user_interface_t>
using get_listener_list_t = typename user_interface_t::listener_list;

template <typename user_interface_t, typename = void>
struct has_listener_list : std::false_type {};

template <typename user_interface_t>
struct has_listener_list<user_interface_t, std::void_t<get_listener_list_t<user_interface_t>>> : std::true_type {};

template <typename list_t, typename... element_t>
struct add_listener_to_list;

template <typename list_t, typename... element_t>
using add_listener_to_list_t = typename add_listener_to_list<list_t, element_t...>::type;

template <typename list_t, template <typename...> typename type_list_like_t, typename... element_t>
struct add_listener_to_list<list_t, type_list_like_t<element_t...>> {
	using type = mp::merge_several_list_t<get_listener_list_t<list_t>, get_listener_list_t<element_t>...>;
};

namespace tls::systems {
	template <typename... user_interface_t>
	class ui_system {
		using user_interface_list = mp::type_list<user_interface_t...>;
		using user_interface_with_listerner_list = mp::copy_list_element_with_condition_meta_function_t<
				user_interface_list
			,	mp::empty_type_list_t
			,	has_listener_list
		>;
		using user_interface_listener_list = mp::remove_duplicate_elements_in_list_t<
			add_listener_to_list_t<
					mp::front_t<user_interface_with_listerner_list>
				,	mp::pop_front_t<user_interface_with_listerner_list>
			>
		>;

		using user_interface_listener_tuple = mp::transform_to_type_list_like_t<user_interface_listener_list, std::tuple>;
		using user_interface_stack = tls::containers::stack<ObjectPointer<IUIElement>, mp::size_v<user_interface_list>>;
		using user_interface_container = std::array<ObjectPointer<IUIElement>, mp::size_v<user_interface_list>>;

	public:
		static auto& instance()
		{
			static ui_system instance{};
			return instance;
		}

		template <typename ui_t, typename = std::enable_if_t<mp::has_type_v<ui_t, user_interface_list>>>
		auto& get_ui_element()
		{
			return *(ui_elements_[mp::get_pos_v<ui_t, user_interface_list>]);
		}

		template <typename ui_t, typename... arg_t>
		auto call_ui_function(std::string_view function_name, arg_t&&... args)
		{
			SUIArguments function_args{};
			(function_args.AddArgument(args), ...);

			get_ui_element<ui_t>().CallFunction(function_name.data(), function_args);
		}

		template <typename ui_t, typename = std::enable_if_t<mp::has_type_v<ui_t, user_interface_list>>>
		auto stack_user_interface()
		{
			if (not ui_elements_stack_.empty())
				DevelopmentTools::set_ui_element_visible(*ui_elements_stack_.top(), false);

			auto& ui_element_pointer = ui_elements_[mp::get_pos_v<ui_t, user_interface_list>];
			DevelopmentTools::set_ui_element_visible(*ui_element_pointer, true);
			ui_elements_stack_.push(ui_element_pointer);
		}

		auto pop_user_interface()
		{
			CRY_ASSERT(not ui_elements_stack_.empty(), "UI stack is empty");

			DevelopmentTools::set_ui_element_visible(*ui_elements_stack_.top(), false);
			ui_elements_stack_.pop();

			if (not ui_elements_stack_.empty())
				DevelopmentTools::set_ui_element_visible(*ui_elements_stack_.top(), true);
		}

		auto top_user_interface() -> ObjectPointer<IUIElement>
		{
			CRY_ASSERT(not ui_elements_stack_.empty(), "UI stack is empty");
			return ui_elements_stack_.top();
		}

		auto clear_user_interface_stack()
		{
			ui_elements_stack_.clear();
		}

	private:
		ui_system()
		{
			initialize_user_interface(user_interface_list{});
			initialize_user_interface_listener(user_interface_with_listerner_list{});
		}

		ui_system(const ui_system&) = default;
		ui_system(ui_system&&) = default;
		ui_system& operator=(const ui_system&) = default;
		ui_system& operator=(ui_system&&) = default;

		~ui_system() = default;

		template <template <typename...> typename type_list_like_t, typename... element_t>
		auto initialize_user_interface(type_list_like_t<element_t...>) -> void
		{
			((initialize_user_interface_impl<element_t>()), ...);
		}

		template <typename ui_t>
		auto initialize_user_interface_impl() -> void
		{
			ui_elements_[mp::get_pos_v<ui_t, user_interface_list>] = DevelopmentTools::get_ui_element(ui_t::name);
		}

		template <template <typename...> typename type_list_like_t, typename... element_t>
		auto initialize_user_interface_listener(type_list_like_t<element_t...>) -> void
		{
			(initialize_user_interface_listener_impl<element_t>(), ...);
		}

		template <typename ui_t>
		auto initialize_user_interface_listener_impl() -> void
		{
			auto& ui_element = ui_elements_[mp::get_pos_v<ui_t, user_interface_with_listerner_list>];
			add_listener(*ui_element, get_listener_list_t<ui_t>{});
		}

		template <template <typename...> typename type_list_like_t, typename... element_t>
		auto add_listener(IUIElement& ui_element, type_list_like_t<element_t...>) -> void
		{
			(add_listener_impl<element_t>(ui_element), ...);
		}
		
		template <typename listener_t>
		auto add_listener_impl(IUIElement& ui_element) -> void
		{
			auto& listener = std::get<listener_t>(listeners_);
			ui_element.AddEventListener(std::addressof(listener), listener_t::event_name_.data());
		}

		user_interface_listener_tuple listeners_{};
		user_interface_stack ui_elements_stack_{};
		user_interface_container ui_elements_{};
	};

	using boomer_shooter_ui_system_t = ui_system<
			main_menu
		,	configuration_menu
		,	pause_menu
		,	dead_menu
		,	player_hud
		,	reward_hud
	>;
}	// namespace tls::systems

#endif // !UI_SYSTEM_H