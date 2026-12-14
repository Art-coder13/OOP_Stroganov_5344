#ifndef GAME_FIELD_H
#define GAME_FIELD_H

#include <memory>
#include <random>
#include <string>
#include <vector>

#include "Cell.h"
#include "Position.h"

class GameField {
	friend class SaveSystem;
public:
	static constexpr int MIN_MAP_SIZE = 8;
	static constexpr int MAX_MAP_SIZE = 30;

	GameField(int width = 16, int height = 12,
		int oneStatusChance = 30, int twoStatusChance = 5,
		int itemStatusChance = 8, int slowTurns = 1,
		int burningTurns = 2, int burningDamage = 3,
		int shieldMin = 3, int shieldMax = 8,
		int wallChance = 14, int slowChance = 26,
		int slowCostMin = 2, int slowCostMax = 3, bool generateRandomTerrain = true);

	int getWidth() const;
	int getHeight() const;
	bool isInside(Position position) const;
	Cell& getCell(Position position);
	const Cell& getCell(Position position) const;
	void makeCellNormalAndPassable(Position position);
	void applyLayout(const std::vector<std::string>& layout);
	void ensureConnected(Position start, const std::vector<Position>& targets,
		const std::vector<Position>& blockedPositions);

private:
	int fieldTotalWidth;
	int fieldTotalHeight;
	std::vector<std::vector<Cell>> mapCellsGrid;
	std::mt19937 pseudoRandomGenerator;
	int oneStatusChance;
	int twoStatusChance;
	int itemStatusChance;
	int slowTurns;
	int burningTurns;
	int burningDamage;
	int shieldMin;
	int shieldMax;
	int wallChance;
	int slowChance;
	int slowCostMin;
	int slowCostMax;

	void generateTerrain();
	void generateCellStatuses(Cell& cell);
	std::unique_ptr<RobotStatus> createRandomStatus();
	bool isReachable(Position start, Position target,
		const std::vector<Position>& blockedPositions) const;
	std::vector<Position> findPath(Position start, Position target,
		const std::vector<Position>& blockedPositions) const;
	bool isBlocked(Position position, const std::vector<Position>& blockedPositions) const;
};

#endif