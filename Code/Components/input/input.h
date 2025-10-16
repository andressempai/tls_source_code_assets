#ifndef INPUT_H
#define INPUT_H

#include "Utils/ObjectPointer.h"

#include <CryEntitySystem/IEntityComponent.h>

struct IActionMapManager;

namespace components {
	class input final : public IEntityComponent {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<input>& desc);

	private:
		void Initialize() override;
		void OnShutDown() override;

		ObjectPointer<IActionMapManager> action_map_manager_{};
	};
}	// namespace components

#endif // !INPUT_H