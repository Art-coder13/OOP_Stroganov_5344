#include "Cell.h"

Cell::Cell(bool passable, int movementCost) {
	isThisCellPassable = passable;
	cellMovementCost = MIN_MOVEMENT_COST;
	setMovementCost(movementCost);
}

bool Cell::isPassable() const {
	return isThisCellPassable;
}

int Cell::getMovementCost() const {
	return cellMovementCost;
}

bool Cell::hasStatuses() const {
	if (cellStatuses.empty() == false) {
		return true;
	}
	return false;
}

std::size_t Cell::getStatusCount() const {
	return cellStatuses.size();
}

std::vector<std::string> Cell::getStatusNames() const {
	std::vector<std::string> names;
	names.reserve(cellStatuses.size());
	for (std::size_t i = 0; i < cellStatuses.size(); i++) {
		RobotStatus* status = cellStatuses[i].get();
		if (status != nullptr) {
			names.push_back(status->getName());
		}
	}
	return names;
}

void Cell::setPassable(bool passable) {
	isThisCellPassable = passable;
}

void Cell::setMovementCost(int movementCost) {
	int validatedCost = movementCost;
	if (validatedCost < MIN_MOVEMENT_COST) {
		validatedCost = MIN_MOVEMENT_COST;
	}
	if (validatedCost > MAX_MOVEMENT_COST) {
		validatedCost = MAX_MOVEMENT_COST;
	}
	cellMovementCost = validatedCost;
}

void Cell::addStatus(std::unique_ptr<RobotStatus> status) {
	if (status != nullptr && cellStatuses.size() < 2) {
		cellStatuses.push_back(std::move(status));
	}
}

std::unique_ptr<RobotStatus> Cell::takeRandomStatus(std::mt19937& randomGenerator, bool allowItemPickup) {
	std::vector<std::size_t> availableStatuses;
	for (std::size_t i = 0; i < cellStatuses.size(); i++) {
		if (allowItemPickup == true || cellStatuses[i]->getType() != StatusType::ItemPickup) {
			availableStatuses.push_back(i);
		}
	}
	if (availableStatuses.empty() == true) {
		return nullptr;
	}
	std::uniform_int_distribution<std::size_t> chooseStatus(0, availableStatuses.size() - 1);
	std::size_t index = availableStatuses[chooseStatus(randomGenerator)];
	std::unique_ptr<RobotStatus> result = std::move(cellStatuses[index]);
	cellStatuses.erase(cellStatuses.begin() + static_cast<std::ptrdiff_t>(index));
	return result;
}

void Cell::clearStatuses() {
	cellStatuses.clear();
}