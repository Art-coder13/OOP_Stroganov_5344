#ifndef CELL_H
#define CELL_H

#include <memory>
#include <random>
#include <string>
#include <vector>

#include "RobotStatus.h"

class Cell {
	friend class SaveSystem;
public:
	static constexpr int MIN_MOVEMENT_COST = 1;
	static constexpr int MAX_MOVEMENT_COST = 3;

	Cell(bool passable = true, int movementCost = MIN_MOVEMENT_COST);
	Cell(Cell&& other) noexcept = default;
	Cell& operator=(Cell&& other) noexcept = default;
	Cell(const Cell&) = delete;
	Cell& operator=(const Cell&) = delete;

	bool isPassable() const;
	int getMovementCost() const;
	bool hasStatuses() const;
	std::size_t getStatusCount() const;
	std::vector<std::string> getStatusNames() const;

	void setPassable(bool passable);
	void setMovementCost(int movementCost);
	void addStatus(std::unique_ptr<RobotStatus> status);
	std::unique_ptr<RobotStatus> takeRandomStatus(std::mt19937& randomGenerator, bool allowItemPickup = true);
	void clearStatuses();

private:
	bool isThisCellPassable;
	int cellMovementCost;
	std::vector<std::unique_ptr<RobotStatus>> cellStatuses;
};

#endif