cmake_minimum_required (VERSION 3.14)
set(CRYENGINE_DIR "C:/Users/andre/AppData/Local/Programs/CRYENGINE Launcher/Engines/crytek/cryengine-57-lts/5.7.1" CACHE STRING "CRYENGINE root directory.")
set(TOOLS_CMAKE_DIR "${CRYENGINE_DIR}/Tools/CMake")

set(PROJECT_BUILD 1)
set(PROJECT_DIR "${CMAKE_SOURCE_DIR}/../")

include("${TOOLS_CMAKE_DIR}/InitialSetup.cmake")
include("${TOOLS_CMAKE_DIR}/CommonOptions.cmake")

add_subdirectory("${CRYENGINE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/CRYENGINE")

include("${TOOLS_CMAKE_DIR}/Configure.cmake")
start_sources()

sources_platform(ALL)
add_sources("Code_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Root"
		"GamePlugin.cpp"
		"StdAfx.cpp"
		"db_perlin.h"
		"DevelopmentTools.h"
		"EventSystem.h"
		"GamePlugin.h"
		"StdAfx.h"
		"Timer.h"
		"TimerManager.h"
)
add_sources("BehaviorTreeNodes_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "BehaviorTreeNodes"
		"BehaviorTreeNodes/Cooldown.cpp"
		"BehaviorTreeNodes/DistanceCheck.cpp"
		"BehaviorTreeNodes/ForceFailure.cpp"
		"BehaviorTreeNodes/ForceRunning.cpp"
		"BehaviorTreeNodes/ForceSuccess.cpp"
		"BehaviorTreeNodes/MeleeAttack.cpp"
		"BehaviorTreeNodes/Search.cpp"
		"BehaviorTreeNodes/SetFlag.cpp"
		"BehaviorTreeNodes/shoot.cpp"
		"BehaviorTreeNodes/StopSearch.cpp"
		"BehaviorTreeNodes/TryStunned.cpp"
		"BehaviorTreeNodes/BehaviorTreeNodesRegistrator.h"
		"BehaviorTreeNodes/CompareKeyWithValue.h"
		"BehaviorTreeNodes/Cooldown.h"
		"BehaviorTreeNodes/DistanceCheck.h"
		"BehaviorTreeNodes/ForceFailure.h"
		"BehaviorTreeNodes/ForceRunning.h"
		"BehaviorTreeNodes/ForceSuccess.h"
		"BehaviorTreeNodes/MeleeAttack.h"
		"BehaviorTreeNodes/Search.h"
		"BehaviorTreeNodes/SetFlag.h"
		"BehaviorTreeNodes/shoot.h"
		"BehaviorTreeNodes/StopSearch.h"
		"BehaviorTreeNodes/TryStunned.h"
)
add_sources("BlackboardKeys_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "BlackboardKeys"
		"BlackboardKeys/BlackboardKeys.h"
)
add_sources("Components_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components"
		"Components/BodyProxy.h"
		"Components/DVEntity.h"
		"Components/Shooter.h"
		"Components/TAnimation.h"
		"Components/UserInterface.h"
)
add_sources("actions_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\actions"
		"Components/actions/force_new_wave_begin.cpp"
		"Components/actions/locomotion.cpp"
		"Components/actions/look.cpp"
		"Components/actions/pause_game.cpp"
		"Components/actions/shoot.cpp"
		"Components/actions/switch_weapon.cpp"
		"Components/actions/force_new_wave_begin.h"
		"Components/actions/locomotion.h"
		"Components/actions/look.h"
		"Components/actions/pause_game.h"
		"Components/actions/shoot.h"
		"Components/actions/switch_weapon.h"
)
add_sources("ai_listener_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\ai_listener"
		"Components/ai_listener/ai_listener.cpp"
		"Components/ai_listener/ai_listener.h"
)
add_sources("ai_observable_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\ai_observable"
		"Components/ai_observable/ai_observable.cpp"
		"Components/ai_observable/ai_observable.h"
)
add_sources("ai_observer_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\ai_observer"
		"Components/ai_observer/ai_observer.cpp"
		"Components/ai_observer/ai_observer.h"
)
add_sources("ammo_crate_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\ammo_crate"
		"Components/ammo_crate/ammo_crate.cpp"
		"Components/ammo_crate/ammo_crate.h"
)
add_sources("animation_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\animation"
		"Components/animation/animation.cpp"
		"Components/animation/animation.h"
)
add_sources("armor_vest_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\armor_vest"
		"Components/armor_vest/armor_vest.cpp"
		"Components/armor_vest/armor_vest.h"
)
add_sources("behavior_tree_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\behavior_tree"
		"Components/behavior_tree/behavior_tree.cpp"
		"Components/behavior_tree/behavior_tree.h"
)
add_sources("body_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\body"
		"Components/body/body.cpp"
		"Components/body/body.h"
)
add_sources("checkpoint_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\checkpoint"
		"Components/checkpoint/checkpoint.cpp"
		"Components/checkpoint/checkpoint.h"
)
add_sources("dynamic_mesh_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\dynamic_mesh"
		"Components/dynamic_mesh/dynamic_mesh.cpp"
		"Components/dynamic_mesh/dynamic_mesh.h"
)
add_sources("enemy_spawner_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\enemy_spawner"
		"Components/enemy_spawner/enemy_spawner.cpp"
		"Components/enemy_spawner/enemy_spawner.h"
)
add_sources("explosive_barrel_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\explosive_barrel"
		"Components/explosive_barrel/explosive_barrel.cpp"
		"Components/explosive_barrel/explosive_barrel.h"
)
add_sources("fireball_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\fireball"
		"Components/fireball/fireball.cpp"
		"Components/fireball/fireball.h"
)
add_sources("footstep_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\footstep"
		"Components/footstep/footstep.cpp"
		"Components/footstep/footstep.h"
)
add_sources("input_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\input"
		"Components/input/input.cpp"
		"Components/input/input.h"
)
add_sources("inventory_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\inventory"
		"Components/inventory/inventory.h"
)
add_sources("item_collector_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\item_collector"
		"Components/item_collector/item_collector.cpp"
		"Components/item_collector/item_collector.h"
)
add_sources("living_physic_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\living_physic"
		"Components/living_physic/living_physic.cpp"
		"Components/living_physic/living_physic.h"
)
add_sources("magazine_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\magazine"
		"Components/magazine/magazine.cpp"
		"Components/magazine/magazine.h"
)
add_sources("male_arms_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\male_arms"
		"Components/male_arms/male_arms.cpp"
		"Components/male_arms/male_arms.h"
)
add_sources("medkit_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\medkit"
		"Components/medkit/medkit.cpp"
		"Components/medkit/medkit.h"
)
add_sources("music_player_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\music_player"
		"Components/music_player/music_player.cpp"
		"Components/music_player/music_player.h"
)
add_sources("muzzle_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\muzzle"
		"Components/muzzle/muzzle.cpp"
		"Components/muzzle/muzzle.h"
)
add_sources("orient_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\orient"
		"Components/orient/orient.cpp"
		"Components/orient/orient.h"
)
add_sources("rotation_movement_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\rotation_movement"
		"Components/rotation_movement/rotation_movement.cpp"
		"Components/rotation_movement/rotation_movement.h"
)
add_sources("simple_mesh_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\simple_mesh"
		"Components/simple_mesh/simple_mesh.cpp"
		"Components/simple_mesh/simple_mesh.h"
)
add_sources("skeletal_mesh_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\skeletal_mesh"
		"Components/skeletal_mesh/skeletal_mesh.cpp"
		"Components/skeletal_mesh/skeletal_mesh.h"
)
add_sources("store_to_magazine_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\store_to_magazine"
		"Components/store_to_magazine/store_to_magazine.cpp"
		"Components/store_to_magazine/store_to_magazine.h"
)
add_sources("wave_manager_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\wave_manager"
		"Components/wave_manager/wave_manager.cpp"
		"Components/wave_manager/wave_manager.h"
)
add_sources("weapons_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\weapons"
		"Components/weapons/double_barrel_shotgun.cpp"
		"Components/weapons/pistol_component.cpp"
		"Components/weapons/rifle_m4_component.cpp"
		"Components/weapons/shotgun_component.cpp"
		"Components/weapons/double_barrel_shotgun.h"
		"Components/weapons/pistol_component.h"
		"Components/weapons/rifle_m4_component.h"
		"Components/weapons/shotgun_component.h"
)
add_sources("weapon_holder_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Components\\\\weapon_holder"
		"Components/weapon_holder/weapon_holder.cpp"
		"Components/weapon_holder/weapon_holder.h"
)
add_sources("containers_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "containers"
		"containers/slotmap.h"
		"containers/stack.h"
)
add_sources("Datas_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Datas"
		"Datas/AmmunitionsData.h"
		"Datas/BehaviorTreeNodesDatas.h"
		"Datas/CharacterData.h"
		"Datas/ComponentsData.h"
		"Datas/WeaponsData.h"
)
add_sources("EntityEventListeners_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "EntityEventListeners"
		"EntityEventListeners/EntityAnimationEventListener.cpp"
		"EntityEventListeners/EntityAttachEventListener.cpp"
		"EntityEventListeners/EntityAnimationEventListener.h"
		"EntityEventListeners/EntityAttachEventListener.h"
)
add_sources("Mixin_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Mixin"
		"Mixin/Explosive.h"
)
add_sources("systems_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "systems"
		"systems/enemy_system.cpp"
		"systems/body_system.h"
		"systems/enemy_system.h"
		"systems/event_system.h"
		"systems/ui_system.h"
)
add_sources("types_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "types"
		"types/ammunition_types.h"
		"types/behavior_tree_nodes_types.h"
		"types/inventory_types.h"
		"types/weapon_box_types.h"
)
add_sources("UIListeners_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "UIListeners"
		"UIListeners/ApplyChanges.cpp"
		"UIListeners/ExitConfiguration.cpp"
		"UIListeners/OpenConfiguration.cpp"
		"UIListeners/QuitGameListener.cpp"
		"UIListeners/ResetChanges.cpp"
		"UIListeners/ResumeGameListener.cpp"
		"UIListeners/RetryGameListener.cpp"
		"UIListeners/ReturnMainMenuListener.cpp"
		"UIListeners/StartGameListener.cpp"
		"UIListeners/ApplyChanges.h"
		"UIListeners/ExitConfiguration.h"
		"UIListeners/OpenConfiguration.h"
		"UIListeners/QuitGameListener.h"
		"UIListeners/ResetChanges.h"
		"UIListeners/ResumeGameListener.h"
		"UIListeners/RetryGameListener.h"
		"UIListeners/ReturnMainMenuListener.h"
		"UIListeners/StartGameListener.h"
)
add_sources("user_code_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "user_code"
)
add_sources("animation_user_code_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "user_code\\\\animation_user_code"
		"user_code/animation_user_code/gun.cpp"
		"user_code/animation_user_code/perderos.cpp"
		"user_code/animation_user_code/player.cpp"
		"user_code/animation_user_code/satyr.cpp"
		"user_code/animation_user_code/zombie.cpp"
		"user_code/animation_user_code/gun.h"
		"user_code/animation_user_code/perderos.h"
		"user_code/animation_user_code/player.h"
		"user_code/animation_user_code/satyr.h"
		"user_code/animation_user_code/zombie.h"
)
add_sources("body_user_code_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "user_code\\\\body_user_code"
		"user_code/body_user_code/player.cpp"
		"user_code/body_user_code/enemy.h"
		"user_code/body_user_code/player.h"
)
add_sources("Utils_uber.cpp"
    PROJECTS Game
    SOURCE_GROUP "Utils"
		"Utils/all_ammunition_list.h"
		"Utils/all_weapon_list.h"
		"Utils/ammo_box.h"
		"Utils/ammo_icon_type.h"
		"Utils/armor.h"
		"Utils/audio_trigger_params.h"
		"Utils/body_part.h"
		"Utils/buoyancy_params.h"
		"Utils/character_dimensions.h"
		"Utils/character_dynamics.h"
		"Utils/damage_Info.h"
		"Utils/dynamic_mesh_type.h"
		"Utils/function_traits.h"
		"Utils/health_pack.h"
		"Utils/light_params.h"
		"Utils/mesh_params.h"
		"Utils/meta_programming.h"
		"Utils/ObjectPointer.h"
		"Utils/ray.h"
		"Utils/shake_params.h"
		"Utils/simulation_params.h"
		"Utils/slotmap_key.h"
		"Utils/Tags.h"
		"Utils/type_alias.h"
		"Utils/volume_update_flag.h"
		"Utils/weapon_box.h"
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/CVarOverrides.h")
    add_sources("NoUberFile"
        PROJECTS Game
        SOURCE_GROUP "Root"
            "CVarOverrides.h"
    )
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/EngineDefineOverrides.h")
    add_sources("NoUberFile"
        PROJECTS Game
        SOURCE_GROUP "Root"
            "EngineDefineOverrides.h"
    )
endif()
end_sources()

CryGameModule(Game FORCE_SHARED PCH "StdAfx.cpp" SOLUTION_FOLDER "Project")

target_include_directories(${THIS_PROJECT}
PRIVATE
    "${CRYENGINE_DIR}/Code/CryEngine/CryCommon"
    "${CRYENGINE_DIR}/Code/CryEngine/CryAction"
    "${CRYENGINE_DIR}/Code/CryEngine/CrySchematyc/Core/Interface"
    "${CRYENGINE_DIR}/Code/CryPlugins/CryDefaultEntities/Module"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "[Cc]lang")
    target_compile_options(${THIS_PROJECT} PRIVATE
        -Wno-unused-variable
        -Wno-reorder
        -Wno-unknown-pragmas
        -Wno-parentheses
        -Wno-switch
        -Wno-format
        -Wno-dynamic-class-memaccess
        -Wno-unused-private-field
        -Wno-unused-value
        -Wno-invalid-offsetof
        -Wno-multichar
        -Wno-char-subscripts
        -Wno-null-conversion
        -Wno-empty-body
        -Wno-unused-lambda-capture
        -Wno-unused-function
        -Wno-tautological-constant-out-of-range-compare
    )
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(${THIS_PROJECT} PRIVATE
        -Wno-unused-function
        -Wno-unused-value
        -Wno-unused-variable
        -Wno-aligned-new
        -Wno-int-in-bool-context
        -Wno-invalid-offsetof
        -Wno-comment
        -Wno-sign-compare
        -Wno-unused-but-set-variable
        -Wno-maybe-uninitialized
        -Wno-misleading-indentation
        -Wno-unused-result
        -Wno-unknown-pragmas
        -Wno-multichar
        -Wno-strict-aliasing
        -Wno-char-subscripts
        -Wno-conversion-null
        -Wno-reorder
        -Wno-parentheses
        -Wno-format
        -Wno-switch
    )
endif()


if(OPTION_ENGINE)
    if(NOT EXISTS "${CRYENGINE_DIR}/Code/Sandbox/EditorQt")
        add_library(Editor STATIC "${CRYENGINE_DIR}/Code/CryEngine/CryCommon/CryCore/Platform/platform.h")
        set_target_properties(Editor PROPERTIES LINKER_LANGUAGE CXX)
        if (WIN32)
            set_visual_studio_debugger_command(Editor "${CRYENGINE_DIR}/bin/win_x64/Sandbox.exe" "-project \"${PROJECT_DIR}/Game.cryproject\"")
        endif()
    endif()
else()
    add_library(GameLauncher STATIC "${CRYENGINE_DIR}/Code/CryEngine/CryCommon/CryCore/Platform/platform.h")
    set_target_properties(GameLauncher PROPERTIES LINKER_LANGUAGE CXX)
    if (WIN32)
        set_visual_studio_debugger_command(GameLauncher "${CRYENGINE_DIR}/bin/win_x64/GameLauncher.exe" "-project \"${PROJECT_DIR}/Game.cryproject\"")
    endif()

    add_library(Editor STATIC "${CRYENGINE_DIR}/Code/CryEngine/CryCommon/CryCore/Platform/platform.h")
    set_target_properties(Editor PROPERTIES LINKER_LANGUAGE CXX)
    if (WIN32)
        set_visual_studio_debugger_command(Editor "${CRYENGINE_DIR}/bin/win_x64/Sandbox.exe" "-project \"${PROJECT_DIR}/Game.cryproject\"")
    endif()

    add_library(GameServer STATIC "${CRYENGINE_DIR}/Code/CryEngine/CryCommon/CryCore/Platform/platform.h")
    set_target_properties(GameServer PROPERTIES LINKER_LANGUAGE CXX)
    if (WIN32)
        set_visual_studio_debugger_command(GameServer "${CRYENGINE_DIR}/bin/win_x64/Game_Server.exe" "-project \"${PROJECT_DIR}/Game.cryproject\"")
    endif()
endif()

# Set StartUp project in Visual Studio
set_solution_startup_target(GameLauncher)

if (WIN32)
    set_visual_studio_debugger_command( ${THIS_PROJECT} "${CRYENGINE_DIR}/bin/win_x64/GameLauncher.exe" "-project \"${PROJECT_DIR}/Game.cryproject\"" )
endif()

#BEGIN-CUSTOM
# Make any custom changes here, modifications outside of the block will be discarded on regeneration.
#END-CUSTOM