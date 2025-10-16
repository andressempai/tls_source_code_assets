#ifndef DYNAMIC_MESH_TYPE_H
#define DYNAMIC_MESH_TYPE_H

#include <CrySchematyc/Reflection/TypeDesc.h>

namespace tls::utils {
	enum struct dynamic_mesh_type {
			Static = 1
		,	Rigid
	};
	
	static void ReflectType(Schematyc::CTypeDesc<dynamic_mesh_type>& desc)
	{
		desc.SetGUID("{B61EA16A-A670-48D0-9603-AC62679929BF}"_cry_guid);
		desc.SetLabel("Mesh Types");
		desc.AddConstant(dynamic_mesh_type::Static, "static", "Static");
		desc.AddConstant(dynamic_mesh_type::Rigid, "rigid", "Rigid");
	}
}	// namespace tls::utils

#endif // !DYNAMIC_MESH_TYPE_H