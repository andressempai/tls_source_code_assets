#ifndef DVENTITY_H
#define DVENTITY_H

#include "systems/event_system.h"
#include "DevelopmentTools.h"

template <typename element_t>
struct transform_into_object_pointer {
	using type = ObjectPointer<element_t>;
};

template <typename element_t>
using get_element_type_t = typename element_t::element_type;

template <typename t, typename = void>
struct has_set_entity_id : std::false_type {};

template <typename t>
struct has_set_entity_id<t, std::void_t<decltype(std::declval<t>().set_entity_id(INVALID_ENTITYID))>> : std::true_type {};

template <
		typename tag_t
	,	typename child_entity_list_t
	,	typename child_entity_event_listener_list_t
	,	typename component_list_t
	,	typename component_data_t
	,	typename type_reflection_data_t
>
class DVEntity : public IEntityComponent {
	using pointer_to_component_list = mp::apply_type_metafunction_to_each_element_in_list_t<
			component_list_t
		,	transform_into_object_pointer
	>;
	using component_tuple = mp::transform_to_type_list_like_t<
			pointer_to_component_list
		,	std::tuple
	>;
	using child_entity_event_listener_tuple = mp::transform_to_type_list_like_t<
			child_entity_event_listener_list_t
		,	std::tuple
	>;

	struct create_component {
		explicit create_component(DVEntity& entity, const component_data_t& data) : entity_{ entity }, data_{ data } {}

		template <typename component_t>
		bool operator()() const
		{
			auto& component = std::get<component_t>(entity_.components_);
			if constexpr (std::is_constructible_v<get_element_type_t<component_t>, component_data_t>)
				component = entity_.m_pEntity->GetOrCreateComponentClass<get_element_type_t<component_t>>(data_);
			else
				component = entity_.m_pEntity->GetOrCreateComponent<get_element_type_t<component_t>>();

			return false;
		}

		DVEntity& entity_;
		const component_data_t& data_;
	};

	struct create_child_entity {
		create_child_entity(DVEntity& entity) : entity_{ entity } {}

		template <typename component_t>
		bool operator()() const
		{
			auto spawn_params = SEntitySpawnParams{};
			spawn_params.sName = "child_entity";
			if (const auto child_entity = DevelopmentTools::create_entity<component_t>(spawn_params)) {
				add_event_listener(child_entity, child_entity_event_listener_list_t{});

				using listeners_with_set_entity_id = mp::conditional_push_back_elements_t<
						has_set_entity_id
					,	mp::empty_type_list_t
					,	child_entity_event_listener_list_t
				>;

				if constexpr (not mp::is_empty_v<listeners_with_set_entity_id>)
					set_entity_id(entity_.get().GetEntityId(), listeners_with_set_entity_id{});

				entity_.get().m_pEntity->AttachChild(child_entity);
			}

			return false;
		}

		template <template <typename...> typename type_list_like_t, typename... listener_t>
		void add_event_listener(IEntity* child_entity, type_list_like_t<listener_t...>) const
		{
			(add_event_listener_impl<listener_t>(child_entity), ...);
		}

		template <typename listener_t>
		void add_event_listener_impl(IEntity* child_entity) const
		{
			auto& listener_object = std::get<listener_t>(entity_.get().child_entity_event_listeners_);
			child_entity->AddEventListener(listener_t::event_to_listen, std::addressof(listener_object));
		}

		template <template <typename...> typename type_list_like_t, typename... listener_t>
		void set_entity_id(EntityId id, type_list_like_t<listener_t...>) const
		{
			(set_entity_id_impl<listener_t>(id), ...);
		}

		template <typename listener_t>
		void set_entity_id_impl(EntityId id) const
		{
			std::get<listener_t>(entity_.get().child_entity_event_listeners_).set_entity_id(id);
		}

		std::reference_wrapper<DVEntity> entity_;
	};

public:
	using Tag = tag_t;
	using Data = component_data_t;

	static void register_component(Schematyc::CEnvRegistrationScope& scope)
	{
		scope.Register(Schematyc::EnvComponent::template MakeShared<DVEntity>(SCHEMATYC_SOURCE_FILE_INFO));
	}

	static void ReflectType(Schematyc::CTypeDesc<DVEntity>& desc)
	{
		desc.SetGUID(type_reflection_data_t::guid);
		desc.SetEditorCategory(type_reflection_data_t::category.data());
		desc.SetName(Schematyc::CTypeName(type_reflection_data_t::name.data()));
		desc.SetLabel(type_reflection_data_t::label.data());
		desc.SetDescription(type_reflection_data_t::description.data());
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton, EEntityComponentFlags::HiddenFromUser });
	}

private:
	void Initialize() override
	{
		tls::systems::boomer_shooter_event_system_t::instance().add_entity(GetEntityId());

		mp::for_each_type(create_component{ *this, Data{} }, component_tuple{});

		if constexpr (not mp::is_empty_v<child_entity_list_t>)
			mp::for_each_type(create_child_entity{ *this }, child_entity_list_t{});
	}

	void OnShutDown() override
	{
		tls::systems::boomer_shooter_event_system_t::instance().remove_entity(GetEntityId());
	}

	component_tuple components_{};
	child_entity_event_listener_tuple child_entity_event_listeners_{};
};

#endif	// !DVENTITY_H