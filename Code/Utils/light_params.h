#ifndef LIGHT_PARAMS_H
#define LIGHT_PARAMS_H

#include <CrySchematyc/MathTypes.h>

namespace tls::utils {
	struct light_params {
		enum class type {
				point
			,	spot
			,	area
		};

		type type_{};
		ColorF color_{ Col_White, 1.0f };
		Schematyc::PositiveFloat radius_{ 10.0f };
		Schematyc::PositiveFloat attenuation_bulb_size_{ 0.1f };
		Schematyc::PositiveFloat diffuse_multiplier_{ 1.0f };
		Schematyc::PositiveFloat specular_multiplier_{ 1.0f };
		bool cast_shadow_{ false };
		bool affect_only_this_area_{ false };
		bool ignored_vis_areas_{ false };
		bool affect_volumetric_fog_{ true };
		bool affect_volumetric_fog_only_{ false };
		bool is_ambient_{ false };
		bool link_to_sky_color_{ false };
	};

	static void ReflectType(Schematyc::CTypeDesc<light_params::type>& desc)
	{
		desc.SetGUID("{2856F2A3-21A6-4248-8608-C049C623678D}"_cry_guid);
		desc.SetLabel("Light Type");
		desc.SetDefaultValue(light_params::type::point);
		desc.AddConstant(light_params::type::point, "point", "Point");
		desc.AddConstant(light_params::type::spot, "spot", "Spot");
		desc.AddConstant(light_params::type::area, "area", "Area");
	}

	static void ReflectType(Schematyc::CTypeDesc<light_params>& desc)
	{
		desc.SetGUID("{BE30EDD2-5223-41CD-BA95-E1E81025A8C3}"_cry_guid);
		desc.SetLabel("Light Params");
		desc.AddMember(
				&light_params::type_
			,	'ltyp'
			,	"type"
			,	"Type"
			,	"Type of the Light."
			,	light_params::type::point
		);

		desc.AddMember(
				&light_params::color_
			,	'lcol'
			,	"color"
			,	"Color"
			,	"Color of the Light."
			,	ColorF{ Col_White, 1.0f }
		);
	
		desc.AddMember(
				&light_params::radius_
			,	'lrad'
			,	"radius"
			,	"Radius"
			,	"Radius of the Light."
			,	10.0f
		);
	
		desc.AddMember(
				&light_params::attenuation_bulb_size_
			,	'latt'
			,	"attenuationbulbsize"
			,	"Attenuation Bulb Size"
			,	"Light Attenuation."
			,	0.1f
		);
	
		desc.AddMember(
				&light_params::diffuse_multiplier_
			,	'dmul'
			,	"diffusemultiplier"
			,	"Diffuse Multiplier"
			,	"How much influence does light have on diffuse."
			,	1.0f
		);
	
		desc.AddMember(
				&light_params::specular_multiplier_
			,	'smul'
			,	"specularmultiplier"
			,	"Specular Multiplier"
			,	"How much influence does light have on specular."
			,	1.0f
		);
	
		desc.AddMember(
				&light_params::cast_shadow_
			,	'lcas'
			,	"castshadow"
			,	"Cast Shadow"
			,	"Control if the Light can cast Shadows."
			,	true
		);
	
		desc.AddMember(
				&light_params::affect_only_this_area_
			,	'laar'
			,	"affectonlythisarea"
			,	"Affect Only This Area"
			,	"Affects only current Area."
			,	false
		);
	
		desc.AddMember(
				&light_params::ignored_vis_areas_
			,	'liga'
			,	"ignorevisareas"
			,	"Ignored Vis Areas"
			,	"Control if the Light Ignore Vis Areas."
			,	false
		);
	
		desc.AddMember(
				&light_params::affect_volumetric_fog_
			,	'lfog'
			,	"affectvolumentricfog"
			,	"Affect Volumentric Fog"
			,	"Affects volumetric fog."
			,	true
		);
	
		desc.AddMember(
				&light_params::affect_volumetric_fog_only_
			,	'lfoo'
			,	"affectvolumentricfogonly"
			,	"Affect Only Volumentric Fog"
			,	"Affects only volumetric fog."
			,	false
		);
	
		desc.AddMember(
				&light_params::is_ambient_
			,	'lamb'
			,	"isambient"
			,	"Is Ambient"
			,	"Check if it is Ambien Light."
			,	false
		);
	
		desc.AddMember(
				&light_params::link_to_sky_color_
			,	'lskc'
			,	"linktoskycolor"
			,	"Link to Sky Color"
			,	"Multiply light color with current sky color."
			,	false
		);
	}
	
	inline bool operator==(const light_params& lhs, const light_params& rhs)
	{
		return memcmp(&lhs, &rhs, sizeof(lhs)) == 0;
	}
	
	inline bool operator!=(const light_params& lhs, const light_params& rhs)
	{
		return !(operator==(lhs, rhs));
	}
}	// namespace tls::utils

#endif // !LIGHT_PARAMS_H