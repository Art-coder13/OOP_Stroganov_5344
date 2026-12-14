CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2
CORE_SOURCES = GameConfig.cpp RobotStatus.cpp RobotAbility.cpp \
	SlowStatus.cpp OverloadStatus.cpp BurningStatus.cpp ShieldStatus.cpp ItemPickupStatus.cpp \
	Inventory.cpp AreaAttackAbility.cpp RangedAttackAbility.cpp HealingAbility.cpp TeleportationAbility.cpp \
	Cell.cpp GameField.cpp Robot.cpp Factory.cpp InputConfig.cpp InputSystem.cpp \
	MovementSystem.cpp EnemyAI.cpp VisibilitySystem.cpp DifficultyModifierSystem.cpp GameEventLogger.cpp Game.cpp Renderer.cpp GameRunner.cpp \
	CustomRenderer.cpp DifficultyManager.cpp FixedLevelGenerator.cpp \
	SingleLog.cpp SeparateLog.cpp SaveSystem.cpp
SOURCES = main.cpp $(CORE_SOURCES)
EXE_NAME = robot_lab3

.PHONY: all build clean run

all: build

build:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(EXE_NAME)

run: build
	./$(EXE_NAME)

clean:
	rm -f $(EXE_NAME) game.log information.log errors.log savegame.dat
	rm -rf build