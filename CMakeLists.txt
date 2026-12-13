cmake_minimum_required(VERSION 3.16)
project(RobotGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(RobotGame
        main.cpp
        Application.cpp
        SaveSystem.cpp
        SnapshotCodec.cpp
        Cell.cpp
        Field.cpp
        VisibilitySystem.cpp
        Robot.cpp
        RobotFactory.cpp
        PathFinder.cpp
        ActionProcessor.cpp
        EnemyAi.cpp
        CombatLog.cpp
        Level.cpp
        RandomGenerator.cpp
        StatusCollection.cpp
        StatusFactory.cpp
        SlowStatus.cpp
        BurningStatus.cpp
        ShieldStatus.cpp
        AttackBoostStatus.cpp
        ItemPickupStatus.cpp
        HealthPackItem.cpp
        EnergyCellItem.cpp
        AttackBoosterItem.cpp
        ItemFactory.cpp
        Inventory.cpp
        AbilityContext.cpp
        AreaStrikeAbility.cpp
        RangedStrikeAbility.cpp
        HealAbility.cpp
        TeleportAbility.cpp
        AbilityFactory.cpp
        AbilityCollection.cpp
)

if(MSVC)
    target_compile_options(RobotGame PRIVATE /W4 /permissive-)
else()
    target_compile_options(RobotGame PRIVATE -Wall -Wextra -Wpedantic)
endif()

foreach(resource levels.txt keys.cfg style.cfg)
    configure_file(${resource} ${resource} COPYONLY)
endforeach()

include(CTest)
if(BUILD_TESTING)
    find_package(Python3 COMPONENTS Interpreter QUIET)
    if(Python3_Interpreter_FOUND)
        add_test(NAME RobotGame.integration
                 COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/integration.py"
                         "$<TARGET_FILE:RobotGame>")
    endif()
endif()
