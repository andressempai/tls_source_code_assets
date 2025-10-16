#ifndef ARMOR_H
#define ARMOR_H

#include <CrySchematyc/Reflection/TypeDesc.h>

namespace tls::utils {
	class armor {
	public:
		static void ReflectType(Schematyc::CTypeDesc<armor>& desc)
		{
			desc.SetGUID("{261BE99B-E8D6-4FDA-B882-DCE8833A6756}"_cry_guid);
			desc.SetLabel("Armor");
			desc.SetDescription("Armor Configuration.");
			desc.AddMember(
					&armor::hardness_
				,	'hard'
				,	"hardness"
				,	"Hardness"
				,	"Hardness."
				,	0
			);
		}

		constexpr armor() : armor(0){}
		explicit constexpr armor(int32 hardness) : max_{ hardness }, hardness_{ hardness } {}

		int32 harm(int32 damage)
		{
			hardness_ -= damage;
		
			return static_cast<int32>(damage * (1.0f - damage_absorption_));
		}

		int32 repair(armor other)
		{
			hardness_ = crymath::clamp(hardness_ + other.hardness_, 0, max_);

			return other.hardness_;
		}

		int32 hardness() const
		{
			return hardness_;
		}

		bool is_in_good_condition() const
		{
			return hardness_ >= max_;
		}

		bool is_broken() const
		{
			return hardness_ <= 0;
		}

	private:
		static constexpr auto damage_absorption_ = 0.5f;
		int32 max_;
		int32 hardness_;
	};

	inline bool operator==(const armor& lhs, const armor& rhs)
	{
		return memcmp(&lhs, &rhs, sizeof(armor)) == 0;
	}

	inline bool operator!=(const armor& lhs, const armor& rhs)
	{
		return !(operator==(lhs, rhs));
	}

	constexpr auto small_armor = armor{ 10 };
	constexpr auto medium_armor = armor{ 50 };
	constexpr auto large_armor = armor{ 100 };
}	// namespace tls::utils

#endif // !ARMOR_H