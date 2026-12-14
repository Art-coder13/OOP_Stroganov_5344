#ifndef MOVEMENT_SYSTEM_H
#define MOVEMENT_SYSTEM_H

#include <memory>
#include <random>
#include <string>
#include <vector>

#include "Factory.h"
#include "GameField.h"
#include "Robot.h"

class MovementSystem {
public:
	struct Result {
		bool moved = false;
		bool interacted = false;
		bool targetDestroyed = false;
		int healthRestored = 0;
		int ranksGained = 0;
		Robot* target = nullptr;
		std::string message;
	};

	MovementSystem(GameField& field, Factory& factory, std::vector<std::unique_ptr<Robot>>& robots);

	Result moveRobot(Robot& robot, Position direction, int maxSteps = -1);
	Result teleportRobot(Robot& robot, Position target);
	Robot* findRobotAt(Position position, const Robot* except = nullptr) const;
	bool isPositionAvailable(Position position) const;
	Position findNextStepToward(const Robot& robot, Position target) const;

private:
	GameField& gameField;
	Factory& robotFactory;
	std::vector<std::unique_ptr<Robot>>& gameRobots;
	std::mt19937 randomGenerator;

	bool isFactoryPosition(Position position) const;
	void applyCellStatus(Robot& robot, Position position, std::string& message);
};

#endif