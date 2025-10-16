#ifndef ENEMY_SPAWNER_H
#define ENEMY_SPAWNER_H

#include "utils/ObjectPointer.h"

#include <CryEntitySystem/IEntityComponent.h>
#include <CrySchematyc/CoreAPI.h>

enum struct enemy_types : uint8;

namespace components {
	class enemy_spawner_component final : public IEntityComponent {
		struct wave {
			using enemy_vector_type = std::vector<enemy_types>;

			friend void ReflectType(Schematyc::CTypeDesc<wave>& desc)
			{
				desc.SetGUID("{C8B65ABC-6D58-4E1D-81C4-243E4587EB4B}"_cry_guid);
				desc.SetDescription("Wave Configuration");
			}

			bool Serialize(Serialization::IArchive& archive)
			{
				std::Serialize(archive, enemies_, "waves", "Waves");
				archive.doc("Total Waves to Spawn Certain amount of Enemies");

				archive(spawn_interval_, "spawninterval", "Spawn Interval(Seconds)");
				archive.doc("Time between enemy spawns");

				archive(can_spawn_instantly_, "canspawninstantly", "Can Spawn Instantly");
				archive.doc("If true, enemies will spawn instantly, otherwise they will spawn with a delay");

				return true;
			}

			bool operator==(const wave& rhs) const
			{
				return 0 == memcmp(this, &rhs, sizeof(rhs));
			}

			bool operator!=(const wave& rhs) const
			{
				return not(operator==(rhs));
			}

			enemy_vector_type enemies_{};
			f32 spawn_interval_{ 10.0f };
			bool can_spawn_instantly_{};
		};

		enum wave_state {
				completed
			,	executing
		};

		using wave_container_type = Schematyc::CArray<wave>;

	public:
		friend void ReflectType(Schematyc::CTypeDesc<enemy_spawner_component>& desc);

		auto are_there_waves_to_start()
		{
			return all_waves_iterator_ < waves_.Size();
		}

		auto id() const -> int32
		{
			return id_;
		}

	private:
		void Initialize() override;
		void ProcessEvent(const SEntityEvent&) override;
		Cry::Entity::EventFlags GetEventMask() const override;

		auto update_current_wave_information() -> void;

		wave_container_type waves_{};
		std::size_t all_waves_iterator_{};

		ObjectPointer<IEntity> wave_manager_{};
		ObjectPointer<wave> current_wave_{};
		std::size_t current_wave_enemy_index_{};
		std::size_t current_wave_max_enemies_{};
		wave_state wave_state_{};
		f32 spawn_interval_{};
		f32 timer_{};

		static inline int32 next_id_{ -1 };
		int32 id_{ ++next_id_ };
	};
}	// namespace components

#endif // !ENEMY_SPAWNER_H