#ifndef FACTORY_H
#define FACTORY_H

#include <vector>

#include "Position.h"

class Factory {
	friend class SaveSystem;
public:
	Factory(Position topLeft = {0, 0}, int spawnInterval = 4, int maxSpawnCount = 4);

	Position getTopLeft() const;
	int getSpawnInterval() const;
	bool isExhausted() const;
	bool contains(Position position) const;
	bool advanceTurn();
	void markSpawned();
	std::vector<Position> getAdjacentPositions() const;

private:
	Position factoryCorner;
	int cooldownTurns;
	int turnsPassed;
	int spawnedCount;
	int maxSpawns;
};

#endif