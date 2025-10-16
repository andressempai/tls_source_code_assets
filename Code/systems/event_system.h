#ifndef NEW_EVENT_SYSTEM_H
#define NEW_EVENT_SYSTEM_H

#include "containers/slotmap.h"
#include "Utils/health_pack.h"
#include "Utils/armor.h"
#include "Utils/meta_programming.h"

#include <functional>
#include <algorithm>

struct single_cast {};
struct multi_cast {};

template <typename cast_tag_t, typename result_t, typename tag_t>
class event;

template <typename cast_tag_t, typename result_t, typename... args_t, typename tag_t>
class event<cast_tag_t, result_t(args_t...), tag_t> {
public:
	using cast_tag_type = cast_tag_t;
	using result_type = result_t;
	using callback_type = std::function<result_type(args_t...)>;

	static_assert(
			std::is_same_v<cast_tag_type, single_cast> or std::is_same_v<cast_tag_type, multi_cast>
		,	"Event Cast Type must be single_cast or multi_cast"
	);

	event() = default;
	event(const callback_type& callback) : callback_{ callback } {}

	void bind(const callback_type& callback)
	{
		callback_ = callback;
	}

	void reset() noexcept
	{
		callback_ = nullptr;
	}

	template <typename... args_t>
	auto send(args_t&&... arguments)
	{
		if constexpr (not std::is_same_v<result_type, void>) {
			if (callback_)
				return callback_(std::forward<args_t>(arguments)...);

			return result_type{};
		}

		if (callback_)
			callback_(std::forward<args_t>(arguments)...);
	}

private:
	callback_type callback_{};
};

enum struct attack_state : uint8 {
		attack_end
	,	attack_to_front
	,	attack_to_side
};

namespace tls::utils {
	enum class volume_update_flag : unsigned char;
}

using collection_event = event<single_cast, void(std::reference_wrapper<IEntity>), struct collection>;
using heal_event = event<single_cast, bool(tls::utils::health_pack), struct heal>;
using repair_armor_event = event<single_cast, bool(tls::utils::armor), struct repair_armor>;
using death_event = event<single_cast, void(), struct death>;
using attack_event = event<single_cast, void(attack_state), struct attack>;
using shoot_event = event<single_cast, void(), struct shoot>;
using wave_start_event = event<single_cast, int32(), struct wave_start>;
using wave_completed_event = event<single_cast, void(int32), struct wave_completed>;
using update_music_volume_event = event<single_cast, void(tls::utils::volume_update_flag), struct update_music_volume>;

template <typename event_t>
struct is_event_multicast_v {
	static constexpr auto value = std::is_same_v<typename event_t::cast_tag_type, multi_cast>;
};

template <typename t>
struct to_slopmap {
	using type = tls::containers::slotmap<t>;
};

template <typename event_t, typename type_list_like_t>
struct is_there_slotmap_from_type_in_type_list;

template <typename event_t, typename type_list_like_t>
constexpr auto is_there_slotmap_from_type_in_type_list_v =
is_there_slotmap_from_type_in_type_list<event_t, type_list_like_t>::value;

template <typename event_t, template <typename...> typename type_list_like_t>
struct is_there_slotmap_from_type_in_type_list<event_t, type_list_like_t<>> : std::false_type {};

template <typename event_t, template <typename...> typename type_list_like_t, typename... ts>
struct is_there_slotmap_from_type_in_type_list<event_t, type_list_like_t<ts...>> {
	static constexpr auto value = (std::is_same_v<tls::containers::slotmap<event_t>, ts> or ...);
};

namespace tls::systems {
	template <typename id_t, typename event_list_t>
	class event_system {
		struct slot {
			static inline std::size_t next_index_ = 0;
			std::size_t next_avaible_index_{ ++next_index_ };
		};

		using slotmap_or_single_event_list = mp::apply_type_metafunction_to_each_element_in_list_with_condition_t<
				event_list_t
			,	to_slopmap
			,	is_event_multicast_v
		>;
		using event_tuple_t = mp::transform_to_type_list_like_t<slotmap_or_single_event_list, std::tuple>;

	public:
		using entity_id_type = id_t;

		static event_system& instance() noexcept
		{
			static event_system system{};
			return system;
		}

		void add_entity(entity_id_type entity_id)
		{
			CRY_ASSERT(size_ < datas_.size(), "To many Entity registered in Event System");

			auto& data = datas_[next_avaible_index_];
			data.first.second = entity_id;
			next_avaible_index_ = data.first.first.next_avaible_index_;

			++size_;
		}

		template <typename event_t>
		auto subscribe(entity_id_type entity_id, typename event_t::callback_type callback)
		{
			const auto iter = std::find_if(datas_.begin(), datas_.end(), [entity_id](const auto& data) {
				return data.first.second == entity_id;
			});

			CRY_ASSERT(iter != datas_.end(), "Entity must be already registered in Event System to Subscribe Event");

			if constexpr (is_there_slotmap_from_type_in_type_list_v<event_t, slotmap_or_single_event_list>) {
				return std::get<tls::containers::slotmap<event_t>>(iter->second).emplace(callback);
			}
			else {
				std::get<event_t>(iter->second).bind(callback);
			}
		}

		template <
				typename event_t
			,	typename = std::enable_if_t<not is_there_slotmap_from_type_in_type_list_v<event_t, slotmap_or_single_event_list>>
		>
		void unsubscribe(entity_id_type entity_id)
		{
			const auto iter = std::find_if(datas_.begin(), datas_.end(), [entity_id](const auto& data) {
				return data.first.second == entity_id;
			});

			CRY_ASSERT(iter != datas_.end(), "Entity must be already registered in Event System to Unsubscribe Event");

			std::get<event_t>(iter->second).reset();
		}

		template <typename event_t>
		void unsubscribe(entity_id_type entity_id, slotmap_key key)
		{
			const auto iter = std::find_if(datas_.begin(), datas_.end(), [entity_id](const auto& data) {
				return data.first.second == entity_id;
			});

			CRY_ASSERT(iter != datas_.end(), "Entity must be already registered in Event System to Unsubscribe Event");

			std::get<tls::containers::slotmap<event_t>>(iter->second).remove(key);
		}

		template <typename event_t, typename... args_t>
		auto send(entity_id_type entity_id, args_t&&... arguments)
		{
			const auto iter = std::find_if(datas_.begin(), datas_.end(), [entity_id](const auto& data) {
				return data.first.second == entity_id;
			});

			CRY_ASSERT(iter != datas_.end(), "Entity must be already registered in Event System to Send Event");

			if constexpr (is_there_slotmap_from_type_in_type_list_v<event_t, slotmap_or_single_event_list>) {
				auto& events = std::get<tls::containers::slotmap<event_t>>(iter->second);
				for (auto& event : events)
					event.send(std::forward<args_t>(arguments)...);
			}
			else {
				return std::get<event_t>(iter->second).send(std::forward<args_t>(arguments)...);
			}
		}

		void remove_entity(entity_id_type entity_id)
		{
			const auto iter = std::find_if(datas_.begin(), datas_.end(), [entity_id](const auto& data) {
				return data.first.second == entity_id;
			});

			CRY_ASSERT(iter != datas_.end(), "Entity must be already registered in Event System");

			iter->first.first.next_avaible_index_ = next_avaible_index_;
			iter->first.second = std::numeric_limits<entity_id_type>::min();
			next_avaible_index_ = datas_.size() - std::distance(iter, datas_.end());

			std::apply([](auto&... events) { (events.reset(), ...); }, iter->second);

			--size_;
		}

		auto check_if_the_entity_is_already_registered(entity_id_type entity_id)
		{
			const auto iter = std::find_if(datas_.begin(), datas_.end(), [entity_id](const auto& data) {
				return data.first.second == entity_id;
			});

			return iter != datas_.end();
		}

	private:
		event_system() = default;
		~event_system() = default;

		event_system(const event_system&) = default;
		event_system(event_system&&) = default;

		event_system& operator=(const event_system&) = default;
		event_system& operator=(event_system&&) = default;

		std::array<std::pair<std::pair<slot, entity_id_type>, event_tuple_t>, 110> datas_{};
		std::size_t next_avaible_index_{};
		std::size_t size_{};
	};

	using all_events = mp::type_list<
			collection_event
		,	heal_event
		,	repair_armor_event
		,	death_event
		,	attack_event
		,	shoot_event
		,	wave_start_event
		,	wave_completed_event
		,	update_music_volume_event
	>;
	using boomer_shooter_event_system_t = event_system<unsigned int, all_events>;
}	// namespace tls::systems

#endif // !NEW_EVENT_SYSTEM_H