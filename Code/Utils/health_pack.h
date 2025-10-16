#ifndef HEALTH_PACK_H
#define HEALTH_PACK_H

#include <CrySchematyc/Reflection/TypeDesc.h>

namespace tls::utils {
	class health_pack {
	public:
		static void ReflectType(Schematyc::CTypeDesc<health_pack>& desc)
		{
			desc.SetGUID("{5E65D446-F0F6-48E6-8618-3681E84B9FA9}"_cry_guid);
			desc.SetLabel("Health Pack");
			desc.SetDescription("Health Pack Configuration.");
			desc.AddMember(
					&health_pack::health_
				,	'hea'
				,	"healthamount"
				,	"Health Amount."
				,	"Maximun Health Amount."
				,	0
			);
		}

		constexpr health_pack() : health_pack(0) {}
		explicit constexpr health_pack(int32 max, int32 health = 0)
			:	max_{ max }
			,	health_{ health > 0 and health <= max ? health : max }
		{}

		int32 harm(int32 amount)
		{
			health_ -= amount;

			return amount;
		}

		int32 fill(health_pack other)
		{
			health_ = crymath::clamp(health_ + other.health_, 0, max_);

			return other.health_;
		}

		int32 health() const
		{
			return health_;
		}

		bool is_full() const
		{
			return health_ >= max_;
		}

		bool is_empty() const
		{
			return health_ <= 0;
		}

	private:
		int32 max_;
		int32 health_;
	};

	inline bool operator==(const health_pack& lhs, const health_pack& rhs)
	{
		return memcmp(&lhs, &rhs, sizeof(health_pack)) == 0;
	}

	inline bool operator!=(const health_pack& lhs, const health_pack& rhs)
	{
		return !(operator==(lhs, rhs));
	}

	constexpr auto small_health_pack = health_pack{ 10 };
	constexpr auto medium_health_pack = health_pack{ 25 };
	constexpr auto large_health_pack = health_pack{ 50 };
	constexpr auto extra_large_health_pack = health_pack{ 100 };
	constexpr auto ultra_large_health_pack = health_pack{ 180 };
}	// namespace tls::utils

#endif // !HEALTH_PACK_H