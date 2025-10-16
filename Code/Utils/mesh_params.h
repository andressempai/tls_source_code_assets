#ifndef MESH_PARAMS_H
#define MESH_PARAMS_H

#include <CrySchematyc/ResourceTypes.h>
#include <CrySchematyc/MathTypes.h>

namespace tls::utils {
	struct mesh_params {
		using ratio = Schematyc::Range<0, 255, 0, 255, int32>;
	
		Schematyc::GeomFileName geometry_file_path_{};
		Schematyc::MaterialFileName material_file_path_{};
		ratio view_distance_ratio_{ 100 };
		ratio lod_ratio_{ 100 };
		bool can_cast_shadow_{ true };
	};
	
	static void ReflectType(Schematyc::CTypeDesc<mesh_params>& desc)
	{
		desc.SetGUID("{77D4720C-3B04-4B7B-823A-A5274C0F6C3F}"_cry_guid);
		desc.SetLabel("Mesh Params");
		desc.AddMember(
				&mesh_params::geometry_file_path_
			,	'mgeo'
			,	"geometry"
			,	"Geometry"
			,	"Geometry File Path"
			,	Schematyc::GeomFileName{}
		);
	
		desc.AddMember(
				&mesh_params::material_file_path_
			,	'mmat'
			,	"material"
			,	"Material"
			,	"Material File Path"
			,	Schematyc::MaterialFileName{}
		);
	
		desc.AddMember(
				&mesh_params::view_distance_ratio_
			,	'vrat'
			,	"viewdistanceratio"
			,	"View Distance Ratio"
			,	"View Distance Ratio"
			,	mesh_params::ratio{ 100 }
		);
	
		desc.AddMember(
				&mesh_params::lod_ratio_
			,	'lrat'
			,	"lodratio"
			,	"LOD Ratio"
			,	"Level of Detail Ratio"
			,	mesh_params::ratio{ 100 }
		);
	
		desc.AddMember(
				&mesh_params::can_cast_shadow_
			,	'cshd'
			,	"cancastshadow"
			,	"Can Cast Shadow"
			,	"Enable/Disable Shadow Casting"
			,	true
		);
	}
	
	inline bool operator==(const mesh_params& lhs, const mesh_params& rhs)
	{
		return memcmp(&lhs, &rhs, sizeof(lhs)) == 0;
	}
	
	inline bool operator!=(const mesh_params& lhs, const mesh_params& rhs)
	{
		return !(operator==(lhs, rhs));
	}
}	// namespace tls::utils

#endif // !MESH_PARAMS_H