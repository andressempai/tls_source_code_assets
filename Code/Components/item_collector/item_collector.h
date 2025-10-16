#ifndef ITEM_COLLECTOR_H
#define ITEM_COLLECTOR_H

#include "Utils/ObjectPointer.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class item_collector final : public IEntityComponent
#ifndef RELEASE
		,	public IEntityComponentPreviewer
#endif // !RELEASE
	{
	public:
		item_collector() = default;

		template <typename data_t>
		item_collector(data_t)
			:	size_{ data_t::trigger_size_x_, data_t::trigger_size_y_, data_t::trigger_size_z_ }
		{}

		friend void ReflectType(Schematyc::CTypeDesc<item_collector>& desc);

	private:
		void Initialize() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;

#ifndef RELEASE
		IEntityComponentPreviewer* GetPreviewer() override;
		void SerializeProperties(Serialization::IArchive& archive) override {}
		void Render(const IEntity& entity, const IEntityComponent& component, SEntityPreviewContext& context) const override;
#endif // !RELEASE

		ObjectPointer<IEntityTriggerComponent> trigger_{};
		Vec3 size_{ ZERO };
	};
}	// namespace components

#endif	// !ITEM_COLLECTOR_H