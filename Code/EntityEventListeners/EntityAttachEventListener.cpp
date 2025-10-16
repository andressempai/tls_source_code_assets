#include "EntityEventListeners/EntityAttachEventListener.h"
#include "Types/inventory_types.h"
#include "Utils/all_weapon_list.h"
#include "DevelopmentTools.h"

template <typename element_t>
using get_tag_t = typename element_t::Tag;

namespace EntityEventListeners {
	template <typename weapon_t>
	bool store_into_inventory_impl(components::weapon_inventory& inventory, IEntity& weapon_entity)
	{
		using weapon_tag = get_tag_t<weapon_t>;

		if (DevelopmentTools::entity_has_component<weapon_t>(weapon_entity)) {
			const auto weapon_iter = inventory.add_item(tls::utils::weapon_box<weapon_tag>{ "", weapon_entity.GetId() });
			auto& iterator = inventory.iterator();
			iterator = weapon_iter;

			return true;
		}

		return false;
	}

	template <template <typename...> typename type_list_like_t, typename... weapon_t>
	void store_into_inventory(components::weapon_inventory& inventory, IEntity& weapon_entity, type_list_like_t<weapon_t...>)
	{
		(store_into_inventory_impl<weapon_t>(inventory, weapon_entity) or ...);
	}

	void EntityAttachEventListener::OnEntityEvent(IEntity* pEntity, const SEntityEvent& event)
	{
		using namespace DevelopmentTools;

		if (const auto parent = search_entity_by_id(static_cast<EntityId>(event.nParam[0]))) {
			if (const auto inventory = get_component_from_entity<components::weapon_inventory>(*parent))
				store_into_inventory(*inventory, *pEntity, tls::utils::all_weapon_list{});

			pEntity->RemoveEventListener(event_to_listen, this);
		}
	}
}	// namespace EntityEventListeners