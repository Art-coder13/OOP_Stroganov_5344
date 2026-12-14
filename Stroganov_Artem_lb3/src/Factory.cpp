#include "Factory.h"

Factory::Factory(Position topLeft, int spawnInterval, int maxSpawnCount) {
	factoryCorner = topLeft;
	turnsPassed = 0;
	spawnedCount = 0;
	cooldownTurns = spawnInterval < 1 ? 1 : spawnInterval;
	maxSpawns = maxSpawnCount < 0 ? 0 : maxSpawnCount;
}

Position Factory::getTopLeft() const { return factoryCorner; }
int Factory::getSpawnInterval() const { return cooldownTurns; }

bool Factory::contains(Position position) const {
	if (position.x >= factoryCorner.x && position.x < factoryCorner.x + 2) {
		if (position.y >= factoryCorner.y && position.y < factoryCorner.y + 2) {
			return true;
		}
	}
	return false;
}

bool Factory::advanceTurn() {
	if (isExhausted() == true) {
		return false;
	}
	turnsPassed = turnsPassed + 1;
	if (turnsPassed >= cooldownTurns) {
		turnsPassed = 0;
		return true;
	}
	return false;
}

void Factory::markSpawned() {
	if (isExhausted() == false) {
		spawnedCount = spawnedCount + 1;
	}
}

bool Factory::isExhausted() const {
	if (spawnedCount >= maxSpawns) {
		return true;
	}
	return false;
}

std::vector<Position> Factory::getAdjacentPositions() const {
	int leftX = factoryCorner.x;
	int topY = factoryCorner.y;
	std::vector<Position> resultPoints;
	resultPoints.push_back({leftX - 1, topY});
	resultPoints.push_back({leftX - 1, topY + 1});
	resultPoints.push_back({leftX + 2, topY});
	resultPoints.push_back({leftX + 2, topY + 1});
	resultPoints.push_back({leftX, topY - 1});
	resultPoints.push_back({leftX + 1, topY - 1});
	resultPoints.push_back({leftX, topY + 2});
	resultPoints.push_back({leftX + 1, topY + 2});
	return resultPoints;
}