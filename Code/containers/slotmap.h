#ifndef SLOTMAP_H
#define SLOTMAP_H

#include "Utils/slotmap_key.h"

#include <cassert>
#include <array>

namespace tls::containers {
	template <typename T, std::size_t capacity = 100>
	class slotmap {
		struct slot {
			tls::types::index_type index_{};
			tls::types::generation_type generation_{};
		};

	public:
		using type = T;
		using slot_storage = std::array<slot, capacity>;
		using data_storage = std::array<type, capacity>;
		using update_key_on_erase_storage = std::array<tls::types::index_type, capacity>;
		using iterator = typename data_storage::iterator;
		using const_iterator = typename data_storage::const_iterator;

		slotmap()
		{
			reset();
		}

		template <typename... args_t>
		auto emplace(args_t&&... args) noexcept
		{
			assert(size_ < capacity);

			const auto temp_free_slot = free_slot_;

			auto& slot = slots_[free_slot_];
			free_slot_ = slot.index_;

			slot.index_ = size_;
			slot.generation_ = generation_;
			
			auto& data = data_[size_];
			auto& erase = erase_[size_];

			data = type{ std::forward<args_t>(args)... };
			erase = temp_free_slot;

			++size_;
			++generation_;

			return make_slotmap_key(temp_free_slot, slot.generation_);
		}

		void remove(slotmap_key key) noexcept
		{
			auto& slot = slots_[key.index_];
			assert(slot.generation_ == key.generation_);

			const auto temp_index = slot.index_;
			slot.index_ = free_slot_;
			slot.generation_ = invalid_generation;

			free_slot_ = key.index_;

			if (temp_index < size_ - 1)
			{
				auto& data = data_[temp_index];
				auto& erase = erase_[temp_index];

				data = data_[size_ - 1];
				erase = erase_[size_ - 1];

				auto& slot_to_update = slots_[erase];
				slot_to_update.index_ = temp_index;
			}

			--size_;
		}

		decltype(auto) operator[](slotmap_key key) noexcept
		{
			auto& slot = slots_[key.index_];
			assert(slot.generation_ == key.generation_);

			return data_[slot.index_];
		}

		decltype(auto) operator[](slotmap_key key) const noexcept
		{
			auto& slot = slots_[key.index_];
			assert(slot.generation_ == key.generation_);

			return data_[slot.index_];
		}

		void reset()
		{
			initialize_slots();

			size_ = 0;
			free_slot_ = 0;
			generation_ = 0;
		}

		auto size() const noexcept
		{
			return size_;
		}

		auto empty() const noexcept
		{
			return size_ == 0;
		}

		iterator begin() noexcept
		{
			return data_.begin();
		}

		iterator end() noexcept
		{
			return data_.begin() + size_;
		}

		const_iterator begin() const noexcept
		{
			return data_.begin();
		}

		const_iterator end() const noexcept
		{
			return data_.begin() + size_;
		}

		const_iterator cbegin() const noexcept
		{
			return data_.cbegin();
		}

		const_iterator cend() const noexcept
		{
			return data_.cbegin() + size_;
		}

	private:
		void initialize_slots()
		{
			for (std::size_t i = 0; i < capacity; ++i) {
				slots_[i].index_ = i + 1;
				slots_[i].generation_ = invalid_generation;
			}
		}

		data_storage data_{};
		update_key_on_erase_storage erase_{};
		slot_storage slots_{};

		tls::types::index_type size_{};
		tls::types::index_type free_slot_{};
		tls::types::generation_type generation_{};
	};
} // namespace tls::containers

#endif // !SLOTMAP_H