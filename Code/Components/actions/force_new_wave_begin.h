#ifndef FORCE_NEW_WAVE_BEGIN_H
#define FORCE_NEW_WAVE_BEGIN_H

#include <CryEntitySystem/IEntityComponent.h>
#include <CryAction/IActionMapManager.h>

namespace tls::actions {
	class force_new_wave_begin final : public IEntityComponent, public IActionListener {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<force_new_wave_begin>& desc);
	
	private:
		void Initialize() override;
		void OnAction(const ActionId& action, int activation_mode, float value) override;
	};
}	// namespace tls::actions

#endif // !FORCE_NEW_WAVE_BEGIN_H