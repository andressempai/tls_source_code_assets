#ifndef BUOYANCY_PARAMS_H
#define BUOYANCY_PARAMS_H

#include <CrySchematyc/MathTypes.h>
#include <CryPhysics/physinterface.h>

namespace tls::utils {
	struct buoyancy_params {
		Schematyc::PositiveFloat water_density_{};
		Schematyc::PositiveFloat water_damping_{};
		Schematyc::PositiveFloat water_resistance_{};

		operator pe_params_buoyancy() const
		{
			auto buoyancy = pe_params_buoyancy{};
			buoyancy.waterDensity = water_density_.value;
			buoyancy.waterDamping = water_damping_.value;
			buoyancy.kwaterResistance = water_resistance_.value;
			return buoyancy;
		}
	};

	static void ReflectType(Schematyc::CTypeDesc<buoyancy_params>& desc)
	{
		desc.SetGUID("{A7C8DA1E-975E-49EE-9BD0-7FC9D52AB8E2}"_cry_guid);
		desc.SetLabel("Buoyancy Params");
		desc.AddMember(
				&buoyancy_params::water_density_
			,	'wden'
			,	"waterdensity"
			,	"Water Density"
			,	"Water Density"
			,	Schematyc::PositiveFloat{}
		);

		desc.AddMember(
				&buoyancy_params::water_damping_
			,	'wdam'
			,	"waterdamping"
			,	"Water Damping"
			,	"Water Damping"
			,	Schematyc::PositiveFloat{}
		);

		desc.AddMember(
				&buoyancy_params::water_resistance_
			,	'wres'
			,	"waterresistance"
			,	"Water Resistance"
			,	"Water Resistance"
			,	Schematyc::PositiveFloat{}
		);
	}

	inline bool operator==(const buoyancy_params& lhs, const buoyancy_params& rhs)
	{
		return memcmp(&lhs, &rhs, sizeof(lhs)) == 0;
	}

	inline bool operator!=(const buoyancy_params& lhs, const buoyancy_params& rhs)
	{
		return !(operator==(lhs, rhs));
	}
}	// namespace tls::utils
#endif // !BUOYANCY_PARAMS_H