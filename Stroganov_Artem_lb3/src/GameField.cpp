#include "GameField.h"

#include <queue>
#include <stdexcept>

#include "BurningStatus.h"
#include "ItemPickupStatus.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"

GameField::GameField(int width, int height, int oneChance, int twoChance, int itemChance, int slowDuration,
	int burnDuration, int burnDamage, int minShield, int maxShield,
	int wallChanceValue, int slowChanceValue, int minSlowCost, int maxSlowCost,
	bool generateRandomTerrain) {
	if (width < MIN_MAP_SIZE || width > MAX_MAP_SIZE ||
		height < MIN_MAP_SIZE || height > MAX_MAP_SIZE) {
		throw std::invalid_argument("Размер поля должен быть от 8 до 30 клеток.");
	}
	if (oneChance < 0 || oneChance > 100 || twoChance < 0 || twoChance > 100 ||
		oneChance > 100 - twoChance) {
		throw std::invalid_argument("Вероятности появления клеток с одним и двумя статусами должны быть в диапазоне от 0 до 100, а их сумма не должна превышать 100.");
	}
	if (itemChance < 0 || itemChance > 100) {
		throw std::invalid_argument("Вероятность появления предмета должна быть в диапазоне от 0 до 100.");
	}
	if (slowDuration < 1) {
		throw std::invalid_argument("Длительность замедления должна быть не меньше одного хода.");
	}
	if (burnDuration < 1 || burnDamage < 1) {
		throw std::invalid_argument("Длительность и урон горения должны быть положительными.");
	}
	if (minShield < 1 || maxShield < minShield) {
		throw std::invalid_argument("Диапазон силы щита должен быть положительным, а максимум не должен быть меньше минимума.");
	}
	if (wallChanceValue < 0 || wallChanceValue > 100 ||
		slowChanceValue < 0 || slowChanceValue > 100 ||
		wallChanceValue > 100 - slowChanceValue) {
		throw std::invalid_argument("Вероятности появления стен и клеток с повышенной стоимостью перемещения должны быть в диапазоне от 0 до 100, а их сумма не должна превышать 100.");
	}
	if (minSlowCost < Cell::MIN_MOVEMENT_COST ||
		maxSlowCost > Cell::MAX_MOVEMENT_COST || maxSlowCost < minSlowCost) {
		throw std::invalid_argument("Стоимость перемещения по замедленным клеткам должна находиться в диапазоне от 1 до 3, максимум не должен быть меньше минимума.");
	}
	fieldTotalWidth = width;
	fieldTotalHeight = height;
	pseudoRandomGenerator = std::mt19937(std::random_device{}());
	oneStatusChance = oneChance;
	twoStatusChance = twoChance;
	itemStatusChance = itemChance;
	slowTurns = slowDuration;
	burningTurns = burnDuration;
	burningDamage = burnDamage;
	shieldMin = minShield;
	shieldMax = maxShield;
	wallChance = wallChanceValue;
	slowChance = slowChanceValue;
	slowCostMin = minSlowCost;
	slowCostMax = maxSlowCost;

	mapCellsGrid.resize(fieldTotalHeight);
	for (int y = 0; y < fieldTotalHeight; y++) {
		mapCellsGrid[y].resize(fieldTotalWidth);
	}
	if (generateRandomTerrain == true) {
		generateTerrain();
	}
}

int GameField::getWidth() const { return fieldTotalWidth; }
int GameField::getHeight() const { return fieldTotalHeight; }

bool GameField::isInside(Position position) const {
	if (position.x >= 0 && position.x < fieldTotalWidth && position.y >= 0 && position.y < fieldTotalHeight) {
		return true;
	}
	return false;
}

Cell& GameField::getCell(Position position) {
	if (isInside(position) == false) {
		throw std::out_of_range("Координаты находятся за пределами поля.");
	}
	return mapCellsGrid[position.y][position.x];
}

const Cell& GameField::getCell(Position position) const {
	if (isInside(position) == false) {
		throw std::out_of_range("Координаты находятся за пределами поля.");
	}
	return mapCellsGrid[position.y][position.x];
}

void GameField::applyLayout(const std::vector<std::string>& layout) {
	if (layout.size() != static_cast<std::size_t>(fieldTotalHeight)) {
		throw std::invalid_argument("Число строк карты не совпадает с высотой поля.");
	}
	for (int y = 0; y < fieldTotalHeight; y++) {
		if (layout[static_cast<std::size_t>(y)].size() != static_cast<std::size_t>(fieldTotalWidth)) {
			throw std::invalid_argument("Длина строки карты не совпадает с шириной поля.");
		}
		for (int x = 0; x < fieldTotalWidth; x++) {
			Cell& cell = mapCellsGrid[y][x];
			char symbol = layout[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
			cell.clearStatuses();
			if (symbol == '#') {
				cell.setPassable(false);
				cell.setMovementCost(1);
			} else if (symbol == '2' || symbol == '3') {
				cell.setPassable(true);
				cell.setMovementCost(symbol - '0');
			} else if (symbol == '.') {
				cell.setPassable(true);
				cell.setMovementCost(1);
			} else {
				throw std::invalid_argument("Неизвестный символ в карте фиксированного уровня.");
			}
		}
	}
}

void GameField::makeCellNormalAndPassable(Position position) {
	Cell& targetCell = getCell(position);
	targetCell.setPassable(true);
	targetCell.setMovementCost(1);
}

void GameField::generateTerrain() {
	std::uniform_int_distribution<int> terrainRoll(1, 100);
	std::uniform_int_distribution<int> slowCost(slowCostMin, slowCostMax);

	for (int y = 0; y < fieldTotalHeight; y++) {
		for (int x = 0; x < fieldTotalWidth; x++) {
			Cell& currentCell = mapCellsGrid[y][x];
			bool isBorder = (x == 0 || y == 0 || x == fieldTotalWidth - 1 || y == fieldTotalHeight - 1);
			if (isBorder == true) {
				currentCell.setPassable(false);
				currentCell.setMovementCost(1);
				continue;
			}

			int rollResult = terrainRoll(pseudoRandomGenerator);
			if (rollResult <= wallChance) {
				currentCell.setPassable(false);
				currentCell.setMovementCost(1);
			} else if (rollResult <= wallChance + slowChance) {
				currentCell.setPassable(true);
				currentCell.setMovementCost(slowCost(pseudoRandomGenerator));
			} else {
				currentCell.setPassable(true);
				currentCell.setMovementCost(1);
			}
			if (currentCell.isPassable() == true) {
				generateCellStatuses(currentCell);
			}
		}
	}
}

void GameField::generateCellStatuses(Cell& cell) {
	std::uniform_int_distribution<int> statusRoll(1, 100);
	int roll = statusRoll(pseudoRandomGenerator);
	int numberOfStatuses = 0;
	if (roll <= twoStatusChance) {
		numberOfStatuses = 2;
	} else if (roll <= twoStatusChance + oneStatusChance) {
		numberOfStatuses = 1;
	}

	for (int i = 0; i < numberOfStatuses; i++) {
		cell.addStatus(createRandomStatus());
	}
}

std::unique_ptr<RobotStatus> GameField::createRandomStatus() {
	std::uniform_int_distribution<int> chooseStatus(1, 100);
	int status = chooseStatus(pseudoRandomGenerator);
	if (status <= itemStatusChance) {
		std::uniform_int_distribution<int> chooseItem(0, 2);
		int item = chooseItem(pseudoRandomGenerator);
		return std::make_unique<ItemPickupStatus>(static_cast<ItemType>(item));
	}
	std::uniform_int_distribution<int> chooseEffect(0, 3);
	std::uniform_int_distribution<int> chooseShield(shieldMin, shieldMax);
	int effect = chooseEffect(pseudoRandomGenerator);
	if (effect == 0) {
		return std::make_unique<SlowStatus>(slowTurns);
	}
	if (effect == 1) {
		return std::make_unique<OverloadStatus>();
	}
	if (effect == 2) {
		return std::make_unique<BurningStatus>(burningTurns, burningDamage);
	}
	return std::make_unique<ShieldStatus>(chooseShield(pseudoRandomGenerator));
}

void GameField::ensureConnected(Position start, const std::vector<Position>& targets,
	const std::vector<Position>& blockedPositions) {
	if (isInside(start) == false || isBlocked(start, blockedPositions) == true) {
		return;
	}
	makeCellNormalAndPassable(start);

	for (std::size_t i = 0; i < targets.size(); i++) {
		Position target = targets[i];
		if (isInside(target) == false || isBlocked(target, blockedPositions) == true) {
			continue;
		}
		makeCellNormalAndPassable(target);
		if (isReachable(start, target, blockedPositions) == true) {
			continue;
		}
		std::vector<Position> path = findPath(start, target, blockedPositions);
		for (std::size_t j = 0; j < path.size(); j++) {
			makeCellNormalAndPassable(path[j]);
		}
	}
}

bool GameField::isReachable(Position start, Position target,
	const std::vector<Position>& blockedPositions) const {
	if (isInside(start) == false || isInside(target) == false) {
		return false;
	}
	std::vector<std::vector<bool>> visited(fieldTotalHeight,
		std::vector<bool>(fieldTotalWidth, false));
	std::queue<Position> positionsToVisit;
	positionsToVisit.push(start);
	visited[start.y][start.x] = true;

	Position directions[4];
	directions[0].x = 0;
	directions[0].y = -1;
	directions[1].x = 0;
	directions[1].y = 1;
	directions[2].x = -1;
	directions[2].y = 0;
	directions[3].x = 1;
	directions[3].y = 0;

	while (positionsToVisit.empty() == false) {
		Position current = positionsToVisit.front();
		positionsToVisit.pop();
		if (current == target) {
			return true;
		}
		for (int i = 0; i < 4; i++) {
			Position next;
			next.x = current.x + directions[i].x;
			next.y = current.y + directions[i].y;
			if (isInside(next) == false || visited[next.y][next.x] == true ||
				getCell(next).isPassable() == false || isBlocked(next, blockedPositions) == true) {
				continue;
			}
			visited[next.y][next.x] = true;
			positionsToVisit.push(next);
		}
	}
	return false;
}

std::vector<Position> GameField::findPath(Position start, Position target,
	const std::vector<Position>& blockedPositions) const {
	std::vector<Position> path;
	if (isInside(start) == false || isInside(target) == false) {
		return path;
	}

	Position invalid;
	invalid.x = -1;
	invalid.y = -1;
	std::vector<std::vector<bool>> visited(fieldTotalHeight,
		std::vector<bool>(fieldTotalWidth, false));
	std::vector<std::vector<Position>> previous(fieldTotalHeight,
		std::vector<Position>(fieldTotalWidth, invalid));
	std::queue<Position> positionsToVisit;
	positionsToVisit.push(start);
	visited[start.y][start.x] = true;

	Position directions[4];
	directions[0].x = 0;
	directions[0].y = -1;
	directions[1].x = 0;
	directions[1].y = 1;
	directions[2].x = -1;
	directions[2].y = 0;
	directions[3].x = 1;
	directions[3].y = 0;

	while (positionsToVisit.empty() == false) {
		Position current = positionsToVisit.front();
		positionsToVisit.pop();
		if (current == target) {
			break;
		}
		for (int i = 0; i < 4; i++) {
			Position next;
			next.x = current.x + directions[i].x;
			next.y = current.y + directions[i].y;
			bool isInnerCell = next.x > 0 && next.y > 0 &&
				next.x < fieldTotalWidth - 1 && next.y < fieldTotalHeight - 1;
			if (isInnerCell == false || visited[next.y][next.x] == true ||
				isBlocked(next, blockedPositions) == true) {
				continue;
			}
			visited[next.y][next.x] = true;
			previous[next.y][next.x] = current;
			positionsToVisit.push(next);
		}
	}

	if (visited[target.y][target.x] == false) {
		return path;
	}
	Position current = target;
	while (current != start) {
		path.push_back(current);
		current = previous[current.y][current.x];
		if (current == invalid) {
			std::vector<Position> emptyPath;
			return emptyPath;
		}
	}
	path.push_back(start);
	return path;
}

bool GameField::isBlocked(Position position,
	const std::vector<Position>& blockedPositions) const {
	for (std::size_t i = 0; i < blockedPositions.size(); i++) {
		if (position == blockedPositions[i]) {
			return true;
		}
	}
	return false;
}