#ifndef CHARACTER_DIMENSIONS_H
#define CHARACTER_DIMENSIONS_H

#include <CrySchematyc/MathTypes.h>
#include <CryPhysics/physinterface.h>

namespace tls::utils {
	struct character_dimensions {
		Schematyc::PositiveFloat height_{};
		Schematyc::PositiveFloat radius_{};
		Schematyc::PositiveFloat height_eyes_{};
		Schematyc::PositiveFloat ground_contact_epsilon_{};
		bool can_use_capsule_{};

		operator pe_player_dimensions() const
		{
			const auto collider_radius = radius_ * 0.5f;
			const auto collider_height = height_ * 0.25f;

			auto dimensions = pe_player_dimensions{};
			dimensions.bUseCapsule = can_use_capsule_;
			dimensions.sizeCollider = { collider_radius, 1.0f, collider_height };
			dimensions.heightPivot = 0.0f;
			dimensions.heightCollider = collider_radius + collider_height + 0.05f;
			dimensions.heightEye = height_eyes_;
			dimensions.groundContactEps = ground_contact_epsilon_;

			return dimensions;
		}
	};

	static void ReflectType(Schematyc::CTypeDesc<character_dimensions>& desc)
	{
		desc.SetGUID("{A774B558-E79D-4460-BBCA-4888584B5F2B}"_cry_guid);
		desc.AddMember(
				&character_dimensions::can_use_capsule_
			,	'cuc'
			,	"canusecapsule"
			,	"Can Use Capsule"
			,	"Allo to use Capsule in Phycical Entity Dimensions"
			,	false
		);

		desc.AddMember(
				&character_dimensions::height_
			,	'hei'
			,	"height"
			,	"Height"
			,	"Character's Height"
			,	Schematyc::PositiveFloat{}
		);

		desc.AddMember(
				&character_dimensions::radius_
			,	'rad'
			,	"radius"
			,	"Radius"
			,	"Character's Radius"
			,	Schematyc::PositiveFloat{}
		);

		desc.AddMember(
				&character_dimensions::height_eyes_
			,	'heie'
			,	"heighteyes"
			,	"Height Eyes"
			,	"Character's Height Eyes"
			,	Schematyc::PositiveFloat{}
		);

		desc.AddMember(
				&character_dimensions::ground_contact_epsilon_
			,	'gce'
			,	"groundcontactepsilon"
			,	"Ground Contact Epsilon"
			,	"Character's Ground Contact Epsilon"
			,	Schematyc::PositiveFloat{}
		);
	}

	inline bool operator==(const character_dimensions& lhs, const character_dimensions& rhs)
	{
		return memcmp(&lhs, &rhs, sizeof(character_dimensions)) == 0;
	}

	inline bool operator!=(const character_dimensions& lhs, const character_dimensions& rhs)
	{
		return !(operator==(lhs, rhs));
	}
}	// namespace tls::utils

#endif // !CHARACTER_DIMENSIONS_H