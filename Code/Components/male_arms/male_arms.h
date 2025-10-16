#ifndef MALE_ARMS_H
#define MALE_ARMS_H

#include "Components/Shooter.h"

namespace components {
	class male_arms final : public Shooter {
	public:
		friend void ReflectType(Schematyc::CTypeDesc<male_arms>& desc);
	
	private:
		Shooter::ViewPoint get_view_point() const override;
		void Initialize() override;
	};
}	// namespace components

#endif // !MALE_ARMS_H