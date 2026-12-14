#include "EnemyAI.h"
#include <algorithm>
#include <cstdlib>
#include <limits>

EnemyAI::EnemyAI(int distance, int chance) {
	randomGenerator = std::mt19937(std::random_device{}());
	randomMoveDistance = distance < 0 ? 0 : distance;
	randomMoveChance = chance < 0 ? 0 : (chance > 100 ? 100 : chance);
}

Robot* EnemyAI::chooseTarget(const Robot& actingRobot, const std::vector<std::unique_ptr<Robot>>& robots) const {
	Robot* closestTarget = nullptr;
	int closestDistance = std::numeric_limits<int>::max();
	for (std::size_t i = 0; i < robots.size(); i++) {
		Robot* robot = robots[i].get();
		if (robot->isAlive() == false || robot->getFaction() == Robot::Faction::Enemy) {
			continue;
		}
		int distance = getDistance(actingRobot.getPosition(), robot->getPosition());
		if (distance < closestDistance) {
			closestDistance = distance;
			closestTarget = robot;
		}
	}
	return closestTarget;
}

std::vector<Position> EnemyAI::getDirectionsToTry(Position from, Position target) {
	std::vector<Position> directions = getRandomDirections();
	int distanceToTarget = getDistance(from, target);
	std::uniform_int_distribution<int> behaviourRoll(1, 100);
	if (distanceToTarget > randomMoveDistance && behaviourRoll(randomGenerator) <= randomMoveChance) {
		return directions;
	}
	for (std::size_t i = 0; i + 1 < directions.size(); i++) {
		for (std::size_t j = 0; j + 1 < directions.size() - i; j++) {
			Position firstPosition;
			firstPosition.x = from.x + directions[j].x;
			firstPosition.y = from.y + directions[j].y;
			Position secondPosition;
			secondPosition.x = from.x + directions[j + 1].x;
			secondPosition.y = from.y + directions[j + 1].y;
			if (getDistance(firstPosition, target) > getDistance(secondPosition, target)) {
				std::swap(directions[j], directions[j + 1]);
			}
		}
	}
	return directions;
}

std::vector<Position> EnemyAI::getRandomDirections() {
	std::vector<Position> directions;
	Position d1; d1.x = 0; d1.y = -1; directions.push_back(d1);
	Position d2; d2.x = 0; d2.y = 1; directions.push_back(d2);
	Position d3; d3.x = -1; d3.y = 0; directions.push_back(d3);
	Position d4; d4.x = 1; d4.y = 0; directions.push_back(d4);
	std::shuffle(directions.begin(), directions.end(), randomGenerator);
	return directions;
}

int EnemyAI::getDistance(Position first, Position second) const {
	int distance = std::abs(first.x - second.x) + std::abs(first.y - second.y);
	return distance;
}