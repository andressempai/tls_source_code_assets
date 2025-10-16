#include "music_player.h"
#include "systems/event_system.h"
#include "Utils/volume_update_flag.h"
#include "DevelopmentTools.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryCore/StaticInstanceList.h>

auto execute_trigger(
		IEntityAudioComponent& audio_component
	,	CryAudio::ControlId audio_trigger_id
	,	CryAudio::AuxObjectId audio_aux_object_id
	,	EntityId entity_id
) -> void
{
#ifndef RELEASE
	if (audio_trigger_id == CryAudio::InvalidControlId)
		return;
#endif // !RELEASE

	audio_component.ExecuteTrigger(audio_trigger_id, audio_aux_object_id, entity_id);
}

auto stop_trigger(
		IEntityAudioComponent& audio_component
	,	CryAudio::ControlId audio_trigger_id
	,	CryAudio::AuxObjectId audio_aux_object_id
) -> void
{
	audio_component.StopTrigger(audio_trigger_id, audio_aux_object_id);
}

void register_music_player_component(Schematyc::IEnvRegistrar& registrar)
{
	registrar.Scope(IEntity::GetEntityScopeGUID()).Register(SCHEMATYC_MAKE_ENV_COMPONENT(components::music_player_component));
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&register_music_player_component);
	
namespace components {
	void ReflectType(Schematyc::CTypeDesc<music_player_component>& desc)
	{
		desc.SetGUID("{F45E79D4-F341-4E29-9576-19AB8444C78C}"_cry_guid);
		desc.SetEditorCategory("Stage Elements");
		desc.SetName(Schematyc::CTypeName("musiccomponent"));
		desc.SetLabel("Music Player");
		desc.SetDescription("Play Music in Scene");
		desc.SetComponentFlags({ EEntityComponentFlags::Singleton });
		desc.AddMember(
				&music_player_component::music_to_play_
			,	'atpr'
			,	"musictoplay"
			,	"Music to Play"
			,	"Music to Play"
			,	tls::utils::audio_trigger_params{}
		);

		desc.AddMember(
				&music_player_component::volume_update_speed_
			,	'vusp'
			,	"volumeupdatespeed"
			,	"Volume Update Speed"
			,	"Volume update speed"
			,	music_player_component::volume_update_speed{ 1.0f }
		);
	}
	
	void music_player_component::Initialize()
	{
		using namespace tls::systems;

		auto& event_system = boomer_shooter_event_system_t::instance();
		event_system.add_entity(GetEntityId());
		event_system.subscribe<update_music_volume_event>(GetEntityId(), [this](tls::utils::volume_update_flag flag)
		{
			volume_update_flag_ = flag;
		});

		audio_component_ = DevelopmentTools::get_or_create_component_to_entity<IEntityAudioComponent>(*m_pEntity);
		CRY_ASSERT(audio_component_, "Audio Component wasn't created");

		execute_trigger(*audio_component_, music_to_play_.audio_id_, audio_aux_object_id_, GetEntityId());
	}
	
	void music_player_component::OnShutDown()
	{
		tls::systems::boomer_shooter_event_system_t::instance().remove_entity(GetEntityId());
	}

	void music_player_component::ProcessEvent(const SEntityEvent& event)
	{
		CRY_ASSERT(audio_component_, "Audio Component must exist before shutdown");

		switch (event.event) {
#ifndef RELEASE
		case Cry::Entity::EEvent::EditorPropertyChanged:
		{
			if (current_music_to_play_id_ != music_to_play_.audio_id_) {
				current_music_to_play_id_ = music_to_play_.audio_id_;

				if (current_music_to_play_id_ != CryAudio::InvalidControlId)
					execute_trigger(*audio_component_, current_music_to_play_id_, audio_aux_object_id_, GetEntityId());
				else
					stop_trigger(*audio_component_, music_to_play_.audio_id_, audio_aux_object_id_);
			}
		}
		break;
#endif // !RELEASE

		case Cry::Entity::EEvent::Update:
		{
			if (volume_update_flag_ == tls::utils::volume_update_flag::none)
				break;

			static constexpr auto param = CryAudio::StringToId("level_01_village_param");

			if (volume_update_flag_ == tls::utils::volume_update_flag::reduce) {
				volume_multiplier_ = LERP(volume_multiplier_, 0.0f, volume_update_speed_.value * event.fParam[0]);
				audio_component_->SetParameter(param, volume_multiplier_);
			}
			else if (volume_update_flag_ == tls::utils::volume_update_flag::increase) {
				volume_multiplier_ = LERP(volume_multiplier_, 1.0f, volume_update_speed_.value * event.fParam[0]);
				audio_component_->SetParameter(param, volume_multiplier_);
			}

			if (volume_multiplier_ < 0.001f) {
				volume_multiplier_ = 0.0f;
				volume_update_flag_ = tls::utils::volume_update_flag::none;
			}
			else if (volume_multiplier_ > 0.99f) {
				volume_multiplier_ = 1.0f;
				volume_update_flag_ = tls::utils::volume_update_flag::none;
			}
		}
		break;

		case Cry::Entity::EEvent::Remove:
		{
			stop_trigger(*audio_component_, music_to_play_.audio_id_, audio_aux_object_id_);
		}
		break;

		}
	}

	Cry::Entity::EventFlags music_player_component::GetEventMask() const
	{
		return
#ifndef RELEASE
			Cry::Entity::EEvent::EditorPropertyChanged |
#endif // !RELEASE
				Cry::Entity::EEvent::Update
			|	Cry::Entity::EEvent::Remove;
	}
}	// namespace components