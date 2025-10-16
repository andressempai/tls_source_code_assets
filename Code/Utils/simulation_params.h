#ifndef SIMULATION_PARAMS_H
#define SIMULATION_PARAMS_H

#include <CrySchematyc/MathTypes.h>
#include <CryPhysics/physinterface.h>

namespace tls::utils {
	struct simulation_params {
		Vec3 gravity_{ ZERO };
		Schematyc::PositiveFloat max_time_step_{ 0.02f };
		Schematyc::PositiveFloat min_energy_{ 0.04f };
		Schematyc::PositiveFloat damping_{ 0.1f };
		Schematyc::PositiveFloat mass_{ 1.0f };
		Schematyc::PositiveFloat friction_{ 0.6f };
		bool enable_physics_{ true };
		bool use_custom_gravity_{ true };
	
		operator pe_simulation_params() const
		{
			auto simulation = pe_simulation_params{};
			simulation.maxTimeStep = max_time_step_;
			simulation.minEnergy = min_energy_;
			simulation.mass = mass_;
			simulation.density = -1.0f;
			simulation.damping = damping_;
			simulation.gravity = gravity_;
			simulation.gravityFreefall = gravity_;
			simulation.maxFriction = friction_;
	
			return simulation;
		}
	};
	
	static void ReflectType(Schematyc::CTypeDesc<simulation_params>& desc)
	{
		desc.SetGUID("{824A03A9-149A-4C39-AFD1-659EDDD6AF17}"_cry_guid);
		desc.SetLabel("Simulation Params");
		desc.AddMember(
				&simulation_params::enable_physics_
			,	'enab'
			,	"enablephysics"
			,	"Enable Physics"
			,	"Enable Physics"
			,	true
		);
	
		desc.AddMember(
				&simulation_params::use_custom_gravity_
			,	'ucgr'
			,	"usecustomgravity"
			,	"Use Custom Gravity"
			,	"Use Custom Gravity"
			,	true
		);
	
		desc.AddMember(
				&simulation_params::gravity_
			,	'sgra'
			,	"gravity"
			,	"Gravity"
			,	"Gravity"
			,	ZERO
		);
	
		desc.AddMember(
				&simulation_params::max_time_step_
			,	'sste'
			,	"maxtimestep"
			,	"Max Time Step"
			,	"Max Time Step"
			,	Schematyc::PositiveFloat{}
		);
	
		desc.AddMember(
				&simulation_params::min_energy_
			,	'sene'
			,	"minenergy"
			,	"Min Energy"
			,	"Min Energy"
			,	Schematyc::PositiveFloat{}
		);
	
		desc.AddMember(
				&simulation_params::damping_
			,	'sdam'
			,	"damping"
			,	"Damping"
			,	"Damping"
			,	Schematyc::PositiveFloat{}
		);
	
		desc.AddMember(
				&simulation_params::mass_
			,	'smas'
			,	"mass"
			,	"Mass"
			,	"Mass in kilograms"
			,	0.0f
		);
	
		desc.AddMember(
				&simulation_params::friction_
			,	'sfri'
			,	"friction"
			,	"Friction"
			,	"Friction"
			,	Schematyc::PositiveFloat{}
		);
	}
	
	inline bool operator==(const simulation_params& lhs, const simulation_params& rhs)
	{
		return memcmp(&lhs, &rhs, sizeof(lhs)) == 0;
	}
	
	inline bool operator!=(const simulation_params& lhs, const simulation_params& rhs)
	{
		return !(operator==(lhs, rhs));
	}
}	// namespace tls::utils

#endif // !SIMULATION_PARAMS_H