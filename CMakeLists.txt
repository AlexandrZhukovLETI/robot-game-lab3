cmake_minimum_required(VERSION 3.16)
project(RobotGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(robot_core
	src/Application.cpp
	src/Session.cpp
	src/SaveFile.cpp
	src/LevelMap.cpp
	src/Bindings.cpp
	src/Ability.cpp
	src/AbilityFactory.cpp
	src/AreaAbility.cpp
	src/AttackBoostStatus.cpp
	src/BurningStatus.cpp
	src/Cell.cpp
	src/ConsoleCommand.cpp
	src/ConsoleRenderer.cpp
	src/Game.cpp
	src/GameController.cpp
	src/GameField.cpp
	src/GameRules.cpp
	src/GridGeometry.cpp
	src/HealingAbility.cpp
	src/Inventory.cpp
	src/LevelFactory.cpp
	src/OverloadStatus.cpp
	src/PickupStatus.cpp
	src/RangedAbility.cpp
	src/Robot.cpp
	src/RobotFactory.cpp
	src/ShieldStatus.cpp
	src/SlowStatus.cpp
	src/StatusEffect.cpp
	src/StatusGenerator.cpp
	src/StatusSet.cpp
	src/TerminalInput.cpp
	src/TeleportAbility.cpp
	src/VisibilityMap.cpp
)
target_include_directories(robot_core PUBLIC src)
if(MSVC)
	target_compile_options(robot_core PRIVATE /W4 /utf-8)
else()
	target_compile_options(robot_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(robot_game src/main.cpp)
target_link_libraries(robot_game PRIVATE robot_core)

include(CTest)
if(BUILD_TESTING)
	add_executable(robot_tests tests/main.cpp tests/CampaignTests.cpp tests/TestSuite.cpp tests/MovementAudit.cpp tests/Lab2Tests.cpp)
	target_include_directories(robot_tests PRIVATE tests)
	target_link_libraries(robot_tests PRIVATE robot_core)
	if(MSVC)
		target_compile_options(robot_tests PRIVATE /utf-8)
	endif()
	add_test(NAME robot_tests COMMAND robot_tests)
endif()

file(COPY config DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")
