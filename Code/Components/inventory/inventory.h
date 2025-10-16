#ifndef INVENTORY_H
#define INVENTORY_H

#include "Utils/meta_programming.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>

#include <array>
#include <optional>
#include <variant>
#include <algorithm>
#include <cassert>

namespace components {
	template <typename reflection_data_t, typename... item_t>
	class inventory final : public IEntityComponent {
	public:
		using ItemList = mp::type_list<item_t...>;
		using Item = std::variant<item_t...>;
		using Box = std::optional<Item>;
		using Container = std::array<Box, mp::size_v<ItemList>>;
		using Iterator = typename Container::iterator;
		using ConstIterator = typename Container::const_iterator;
		using ReverseIterator = typename Container::reverse_iterator;
		using ConstReverseIterator = typename Container::const_reverse_iterator;

		friend auto ReflectType(Schematyc::CTypeDesc<inventory>& desc) -> void
		{
			desc.SetGUID(reflection_data_t::guid);
			desc.SetEditorCategory(reflection_data_t::category.data());
			desc.SetName(Schematyc::CTypeName(reflection_data_t::name.data()));
			desc.SetLabel(reflection_data_t::label.data());
			desc.SetDescription(reflection_data_t::description.data());
			desc.SetComponentFlags(EEntityComponentFlags::Singleton);
		}

		static auto register_component(Schematyc::CEnvRegistrationScope& scope) -> void
		{
			scope.Register(Schematyc::EnvComponent::template MakeShared<inventory>(SCHEMATYC_SOURCE_FILE_INFO));
		}

		static constexpr auto size = mp::size_v<ItemList>;

		template <typename item_t, typename = std::enable_if_t<mp::has_type_v<item_t, ItemList>>>
		auto contain() const -> bool
		{
			return inventory_[mp::get_pos_v<item_t, ItemList>].has_value();
		}

		template <typename item_t>
		auto add_item(const item_t& item) -> Iterator
		{
			Iterator item_slot = get<item_t>();
			*item_slot = item;

			return item_slot;
		}

		template <typename item_t>
		[[nodiscard]] auto get() -> Iterator
		{
			return get_impl<item_t>(this);
		}

		template <typename item_t>
		[[nodiscard]] auto get() const -> ConstIterator
		{
			return get_impl<item_t>(this);
		}

		auto clear() -> void
		{
			std::for_each(std::begin(inventory_), std::end(inventory_), [](Box& item_box) { item_box.reset(); });
		}

		auto begin() -> Iterator
		{
			return inventory_.begin();
		}

		auto end() -> Iterator
		{
			return inventory_.end();
		}

		auto begin() const -> ConstIterator
		{
			return inventory_.begin();
		}

		auto end() const -> ConstIterator
		{
			return inventory_.end();
		}

		auto cbegin() const -> ConstIterator
		{
			return inventory_.cbegin();
		}

		auto cend() const -> ConstIterator
		{
			return inventory_.cend();
		}

		auto crbegin() const -> ConstReverseIterator
		{
			return inventory_.crbegin();
		}

		auto crend() const -> ConstReverseIterator
		{
			return inventory_.crend();
		}

		[[nodiscard]] auto iterator() -> ConstIterator&
		{
			return iterator_;
		}

	private:
		template <typename item_t, typename self_t, typename = std::enable_if_t<mp::has_type_v<item_t, ItemList>>>
		static auto get_impl(self_t&& self) -> Iterator
		{
			return std::next(self->inventory_.begin(), mp::get_pos_v<item_t, ItemList>);
		}

		Container inventory_{};
		ConstIterator iterator_{ begin() };
	};
}	// namespace components

#endif // !INVENTORY_H