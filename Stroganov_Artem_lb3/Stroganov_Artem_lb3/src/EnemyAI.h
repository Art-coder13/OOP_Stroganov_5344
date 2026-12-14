#ifndef ENEMY_AI_H
#define ENEMY_AI_H

#include <memory>
#include <random>
#include <vector>

#include "Robot.h"

class EnemyAI {
	friend class SaveSystem;
public:
	EnemyAI(int randomMoveDistance = 6, int randomMoveChance = 25);

	Robot* chooseTarget(const Robot& actingRobot, const std::vector<std::unique_ptr<Robot>>& robots) const;
	std::vector<Position> getDirectionsToTry(Position from, Position target);
	std::vector<Position> getRandomDirections();

private:
	std::mt19937 randomGenerator;
	int randomMoveDistance;
	int randomMoveChance;
	int getDistance(Position first, Position second) const;
};

#endif