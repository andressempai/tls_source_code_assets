#ifndef SIMPLE_MESH_H
#define SIMPLE_MESH_H

#include "Utils/mesh_params.h"

#include <CryEntitySystem/IEntityComponent.h>

namespace components {
	class simple_mesh final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<simple_mesh>& desc);
	
		simple_mesh() = default;
	
	private:
		void Initialize() override;
		void ProcessEvent(const SEntityEvent& event) override;
		Cry::Entity::EventFlags GetEventMask() const override;
	
		tls::utils::mesh_params mesh_params_{};
	};
}	// namespace components
#endif // !SIMPLE_MESH_H