cmake_minimum_required(VERSION 3.10)
project(robot_lab3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CORE_SOURCES
	GameConfig.cpp RobotStatus.cpp RobotAbility.cpp
	SlowStatus.cpp OverloadStatus.cpp BurningStatus.cpp ShieldStatus.cpp ItemPickupStatus.cpp
	Inventory.cpp AreaAttackAbility.cpp RangedAttackAbility.cpp HealingAbility.cpp TeleportationAbility.cpp
	Cell.cpp GameField.cpp Robot.cpp Factory.cpp InputConfig.cpp InputSystem.cpp
	MovementSystem.cpp EnemyAI.cpp VisibilitySystem.cpp DifficultyModifierSystem.cpp GameEventLogger.cpp Game.cpp Renderer.cpp GameRunner.cpp
	CustomRenderer.cpp DifficultyManager.cpp FixedLevelGenerator.cpp
	SingleLog.cpp SeparateLog.cpp SaveSystem.cpp
)

add_executable(robot_lab3 main.cpp ${CORE_SOURCES})
target_compile_options(robot_lab3 PRIVATE -Wall -Wextra -pedantic)