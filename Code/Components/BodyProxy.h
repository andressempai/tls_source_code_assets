#ifndef BODY_PROXY_H
#define BODY_PROXY_H

#include "BodyManager.h"
#include "Utils/Tags.h"
#include "systems/ui_system.h"

#include <CryEntitySystem/IEntityComponent.h>

template <typename event_t, typename = void>
struct has_set_body : std::false_type {};

template <typename event_t>
struct has_set_body<event_t, std::void_t<decltype(std::declval<event_t>().set_body(nullptr))>> : std::true_type {};

template <
		typename body_t
	,	typename tag_t
	,	typename reflection_data_t
	,	typename game_event_list_t
>
class BodyProxy final : public IEntityComponent {
	using game_event_tuple = mp::transform_to_type_list_like_t<game_event_list_t, std::tuple>;

public:
	using Tag = tag_t;

	friend void ReflectType(Schematyc::CTypeDesc<BodyProxy>& desc)
	{
		desc.SetGUID(reflection_data_t::guid);
		desc.SetEditorCategory(reflection_data_t::category.data());
		desc.SetName(Schematyc::CTypeName(reflection_data_t::name.data()));
		desc.SetLabel(reflection_data_t::label.data());
		desc.SetDescription(reflection_data_t::description.data());
		desc.SetComponentFlags(EEntityComponentFlags::Singleton);
	}

	static void register_component(Schematyc::CEnvRegistrationScope& scope)
	{
		scope.Register(Schematyc::EnvComponent::template MakeShared<BodyProxy>(SCHEMATYC_SOURCE_FILE_INFO));
	}

private:
	void Initialize() override
	{
		auto& body = body_system::instance().create_body<body_t>(GetEntityId());
		auto& body_part = std::get<body_t>(body);

		set_body_into_events(body_part, game_event_list_t{});

		if constexpr (std::is_same_v<tag_t, Tags::Player>) {
			send_health_update_event(body_part);
			send_armor_update_event(body_part);
		}

		std::apply([&](auto&&... event) { (event.subcribe_to_event(GetEntityId()), ...); }, events_);
	}

	void OnShutDown() override
	{
		body_system::instance().remove_body(GetEntityId());
		std::apply([this](auto&&... event) { (event.unscribe_to_event(GetEntityId()), ...); }, events_);
	}

	void send_armor_update_event(body_t& body_part)
	{
		int32 hardness{};
		if (body_part.armor_)
			hardness = body_part.armor_->hardness();
		
		tls::systems::boomer_shooter_ui_system_t::instance().call_ui_function<player_hud>(
				"update_armor_hardness"
			,	hardness
		);
	}

	void send_health_update_event(body_t& body_part)
	{
		tls::systems::boomer_shooter_ui_system_t::instance().call_ui_function<player_hud>(
				"update_health_pack"
			,	body_part.health_pack_.health()
		);
	}

	template <template <typename...> typename type_list_like_t, typename... event_t>
	constexpr void set_body_into_events(body_t& body, type_list_like_t<event_t...>)
	{
		(set_body_into_event_impl(body, std::get<event_t>(events_)), ...);
	}

	template <typename event_t>
	static constexpr void set_body_into_event_impl(body_t& body, event_t& event)
	{
		if constexpr (has_set_body<event_t>::value)
			event.set_body(std::addressof(body));
	}

	game_event_tuple events_{};
};

#endif // !BODY_PROXY_H