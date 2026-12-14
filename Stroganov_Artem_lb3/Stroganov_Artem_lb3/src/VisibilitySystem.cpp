#include "VisibilitySystem.h"
#include <cstdlib>

VisibilitySystem::VisibilitySystem(GameField& field, const Factory& factory)
	: gameField(field), robotFactory(factory) {
	int height = field.getHeight();
	int width = field.getWidth();

	rememberedSpecialCells.resize(height);
	for (int y = 0; y < height; y++) {
		rememberedSpecialCells[y].resize(width);
		for (int x = 0; x < width; x++) {
			rememberedSpecialCells[y][x] = false;
		}
	}

	rememberedStatusCells.resize(height);
	for (int y = 0; y < height; y++) {
		rememberedStatusCells[y].resize(width);
		for (int x = 0; x < width; x++) {
			rememberedStatusCells[y][x] = false;
		}
	}

	rememberedStatusNames.resize(height);
	for (int y = 0; y < height; y++) {
		rememberedStatusNames[y].resize(width);
	}

	factoryDiscovered = false;
}

void VisibilitySystem::update(const Robot& player) {
	int height = gameField.getHeight();
	int width = gameField.getWidth();
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			Position position;
			position.x = x;
			position.y = y;
			if (isVisible(position, player) == false) {
				continue;
			}

			const Cell& cell = gameField.getCell(position);
			if (cell.isPassable() == false || cell.getMovementCost() > 1 || cell.hasStatuses() == true) {
				rememberedSpecialCells[y][x] = true;
			}

			rememberedStatusNames[y][x] = cell.getStatusNames();
			if (rememberedStatusNames[y][x].empty() == false) {
				rememberedStatusCells[y][x] = true;
			} else {
				rememberedStatusCells[y][x] = false;
			}

			if (robotFactory.contains(position) == true) {
				factoryDiscovered = true;
			}
		}
	}
}

bool VisibilitySystem::isVisible(Position position, const Robot& player) const {
	Position playerPosition = player.getPosition();
	int distance = std::abs(position.x - playerPosition.x) + std::abs(position.y - playerPosition.y);
	bool isWithinRange = (distance <= player.getVisibilityRange());
	return isWithinRange;
}

bool VisibilitySystem::isRememberedSpecial(Position position) const {
	if (gameField.isInside(position) == false) {
		return false;
	}
	bool result = rememberedSpecialCells[position.y][position.x];
	return result;
}

bool VisibilitySystem::isRememberedStatusCell(Position position) const {
	if (gameField.isInside(position) == false) {
		return false;
	}
	bool result = rememberedStatusCells[position.y][position.x];
	return result;
}

std::vector<std::string> VisibilitySystem::getRememberedStatusNames(Position position) const {
	if (gameField.isInside(position) == false) {
		std::vector<std::string> emptyResult;
		return emptyResult;
	}
	return rememberedStatusNames[position.y][position.x];
}

bool VisibilitySystem::isFactoryDiscovered() const {
	return factoryDiscovered;
}