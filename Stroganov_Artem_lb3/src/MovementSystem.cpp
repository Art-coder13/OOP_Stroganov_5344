#include "MovementSystem.h"

#include <queue>
#include <sstream>

MovementSystem::MovementSystem(GameField& field, Factory& factory,
	std::vector<std::unique_ptr<Robot>>& robots)
	: gameField(field), robotFactory(factory), gameRobots(robots),
	  randomGenerator(std::random_device{}()) {}

MovementSystem::Result MovementSystem::moveRobot(Robot& robot, Position direction, int maxSteps) {
	Result result;
	if (!robot.canMove()) {
		result.message = "Робот не может двигаться из-за замедления.";
		return result;
	}

	Position startPosition = robot.getPosition();
	int remainingSpeed = robot.getSpeed();
	int stepsTaken = 0;

	while (remainingSpeed > 0 && robot.isAlive()) {
		if (maxSteps >= 0 && stepsTaken >= maxSteps) {
			break;
		}
		Position nextPosition{robot.getPosition().x + direction.x,
			robot.getPosition().y + direction.y};

		if (!gameField.isInside(nextPosition) || !gameField.getCell(nextPosition).isPassable() || isFactoryPosition(nextPosition)) {
			if (!result.moved) {
				result.message = "Путь перекрыт: туда нельзя пройти.";
			}
			break;
		}

		int movementCost = gameField.getCell(nextPosition).getMovementCost();
		if (movementCost > remainingSpeed) {
			if (!result.moved) {
				result.message = "Не хватает скорости, чтобы пройти по этой клетке.";
			}
			break;
		}

		Robot* otherRobot = findRobotAt(nextPosition, &robot);
		if (otherRobot != nullptr) {
			result.interacted = true;
			result.target = otherRobot;
			std::string targetName = otherRobot->getName();
			int oldHealth = otherRobot->getHealth();
			if (robot.isFriendlyTo(*otherRobot)) {
				robot.interactWith(*otherRobot);
				result.healthRestored = otherRobot->getHealth() - oldHealth;
				result.message = robot.getName() + " помог роботу " + targetName + ": восстановлено " + std::to_string(result.healthRestored) + " здоровья.";
			} else {
				result.targetDestroyed = robot.interactWith(*otherRobot);
				std::ostringstream message;
				message << robot.getName() << " атакует " << targetName << " и наносит " << robot.getAttack() << " урона";
				if (result.targetDestroyed) {
					message << ". Враг уничтожен";
					if (robot.getFaction() == Robot::Faction::Player) {
						result.ranksGained = robot.gainExperience(robot.getExperienceReward());
						message << ", получено " << robot.getExperienceReward() << " опыта";
						if (result.ranksGained > 0) {
							message << ". Новый ранг: " << robot.getRank();
						}
					}
				} else {
					message << ". Здоровье цели: " << otherRobot->getHealth() << "/" << otherRobot->getMaxHealth();
				}
				message << ".";
				result.message = message.str();
			}
			return result;
		}

		robot.setPosition(nextPosition);
		remainingSpeed -= movementCost;
		result.moved = true;
		++stepsTaken;
		applyCellStatus(robot, nextPosition, result.message);
	}

	if (result.message.empty()) {
		if (result.moved) {
			result.message = robot.getName() + " переместился с (" +
				std::to_string(startPosition.x) + ", " + std::to_string(startPosition.y) + ") на (" +
				std::to_string(robot.getPosition().x) + ", " +
				std::to_string(robot.getPosition().y) + ").";
		} else {
			result.message = "Перемещение не выполнено.";
		}
	}
	return result;
}

MovementSystem::Result MovementSystem::teleportRobot(Robot& robot, Position target) {
	Result result;
	if (!robot.canMove()) {
		result.message = "Робот не может телепортироваться из-за замедления.";
		return result;
	}
	if (!isPositionAvailable(target)) {
		result.message = "Выбранная клетка занята или непроходима.";
		return result;
	}
	Position oldPosition = robot.getPosition();
	robot.setPosition(target);
	result.moved = true;
	result.message = "Робот телепортировался с (" + std::to_string(oldPosition.x) + ", " +
		std::to_string(oldPosition.y) + ") на (" + std::to_string(target.x) + ", " +
		std::to_string(target.y) + ").";
	applyCellStatus(robot, target, result.message);
	return result;
}

void MovementSystem::applyCellStatus(Robot& robot, Position position, std::string& message) {
	Cell& cell = gameField.getCell(position);
	bool allowItemPickup = robot.getFaction() == Robot::Faction::Player;
	std::unique_ptr<RobotStatus> status = cell.takeRandomStatus(randomGenerator, allowItemPickup);
	if (status == nullptr) {
		return;
	}
	std::string statusName = status->getName();
	robot.addStatus(std::move(status));
	if (robot.getFaction() == Robot::Faction::Player) {
		message += " Найдено: " + statusName + ".";
	}
}

Robot* MovementSystem::findRobotAt(Position position, const Robot* except) const {
	for (std::size_t i = 0; i < gameRobots.size(); i++) {
		Robot* robot = gameRobots[i].get();
		if (robot != except && robot->isAlive() && robot->getPosition() == position) {
			return robot;
		}
	}
	return nullptr;
}

bool MovementSystem::isPositionAvailable(Position position) const {
	if (!gameField.isInside(position)) {
		return false;
	}
	if (!gameField.getCell(position).isPassable()) {
		return false;
	}
	if (isFactoryPosition(position)) {
		return false;
	}
	return findRobotAt(position) == nullptr;
}

bool MovementSystem::isFactoryPosition(Position position) const {
	return robotFactory.contains(position);
}

Position MovementSystem::findNextStepToward(const Robot& robot, Position target) const {
	Position from = robot.getPosition();
	Position stopPosition{0, 0};
	if (from == target) {
		return stopPosition;
	}
	int width = gameField.getWidth();
	int height = gameField.getHeight();
	Position invalid{-1, -1};
	std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
	std::vector<std::vector<Position>> parent(height, std::vector<Position>(width, invalid));
	std::queue<Position> positions;
	positions.push(from);
	visited[from.y][from.x] = true;
	const Position directions[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

	while (!positions.empty()) {
		Position current = positions.front();
		positions.pop();
		if (current == target) {
			break;
		}
		for (int i = 0; i < 4; i++) {
			Position next{current.x + directions[i].x, current.y + directions[i].y};
			if (!gameField.isInside(next) || visited[next.y][next.x]) {
				continue;
			}
			const Cell& nextCell = gameField.getCell(next);
			if (!nextCell.isPassable() || isFactoryPosition(next)) {
				continue;
			}
			if (next != target && nextCell.getMovementCost() > robot.getSpeed()) {
				continue;
			}
			if (next != target && findRobotAt(next) != nullptr) {
				continue;
			}
			visited[next.y][next.x] = true;
			parent[next.y][next.x] = current;
			positions.push(next);
		}
	}

	if (!gameField.isInside(target) || !visited[target.y][target.x]) {
		return stopPosition;
	}
	Position current = target;
	while (parent[current.y][current.x] != from) {
		current = parent[current.y][current.x];
		if (current == invalid) {
			return stopPosition;
		}
	}
	return Position{current.x - from.x, current.y - from.y};
}