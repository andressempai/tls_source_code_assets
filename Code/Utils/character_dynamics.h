#ifndef CHARACTER_DYNAMICS_H
#define CHARACTER_DYNAMICS_H

#include <CrySchematyc/MathTypes.h>
#include <CryPhysics/physinterface.h>

namespace tls::utils {
	struct character_dynamics {
		Vec3 gravity_{ ZERO };
		Schematyc::PositiveFloat mass_{};
		Schematyc::PositiveFloat air_control_{};
		Schematyc::PositiveFloat air_resistance_{};
		Schematyc::PositiveFloat inertia_{};
		Schematyc::PositiveFloat inertia_acceleration_{};
		bool can_use_custom_gravity_{};

		operator pe_player_dynamics() const
		{
			auto dynamics = pe_player_dynamics{};
			dynamics.gravity = gravity_;
			dynamics.mass = mass_;
			dynamics.kAirControl = air_control_;
			dynamics.kAirResistance = air_resistance_;
			dynamics.kInertia = inertia_;
			dynamics.kInertiaAccel = inertia_acceleration_;
			dynamics.minSlideAngle = 70.0f;
			dynamics.maxClimbAngle = 50.0f;
			dynamics.maxJumpAngle = 50.0f;
			dynamics.minFallAngle = 80.0f;
			dynamics.maxVelGround = 16.0f;

			return dynamics;
		}
	};

	static void ReflectType(Schematyc::CTypeDesc<character_dynamics>& desc)
	{
		desc.SetGUID("{D24DC360-CAE5-4D33-AE58-BDD1D6E85016}"_cry_guid);
		desc.AddMember(
				&character_dynamics::can_use_custom_gravity_
			,	'cucg'
			,	"canusecustomgravity"
			,	"Can Use Custom Gravity"
			,	"Allow to use the custom gravity"
			,	true
		);

		desc.AddMember<Vec3>(
				&character_dynamics::gravity_
			,	'grav'
			,	"gravity"
			,	"Gravity"
			,	"Charater's Custom Gravity"
			,	ZERO
		);

		desc.AddMember(
				&character_dynamics::mass_
			,	'mass'
			,	"mass"
			,	"Mass"
			,	"Character's Mass in kilograms"
			,	Schematyc::PositiveFloat{}
		);

		desc.AddMember(
				&character_dynamics::air_control_
			,	'acon'
			,	"aircontrol"
			,	"Air Control"
			,	"Character's Air Control"
			,	Schematyc::PositiveFloat{}
		);

		desc.AddMember(
				&character_dynamics::air_resistance_
			,	'ares'
			,	"airresistance"
			,	"Air Resistance"
			,	"Character's Air Resistance"
			,	Schematyc::PositiveFloat{}
		);

		desc.AddMember(
				&character_dynamics::inertia_
			,	'iner'
			,	"deaccelerateinertia"
			,	"De Accelerate Inertia"
			,	"Character's Inertia coefficient"
			,	Schematyc::PositiveFloat{}
		);

		desc.AddMember(
				&character_dynamics::inertia_acceleration_
			,	'iacc'
			,	"inertiaacceleration"
			,	"Inertia Acceleration"
			,	"Character's Inertia Acceleration"
			,	Schematyc::PositiveFloat{}
		);
	}

	inline bool operator==(const character_dynamics& lhs, const character_dynamics& rhs)
	{
		return memcmp(&lhs, &rhs, sizeof(character_dynamics)) == 0;
	}

	inline bool operator!=(const character_dynamics& lhs, const character_dynamics& rhs)
	{
		return !(operator==(lhs, rhs));
	}
}	// namespace tls::utils

#endif // !CHARACTER_DYNAMICS_H