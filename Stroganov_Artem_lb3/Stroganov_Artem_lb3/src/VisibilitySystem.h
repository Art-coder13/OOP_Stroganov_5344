#ifndef VISIBILITY_SYSTEM_H
#define VISIBILITY_SYSTEM_H

#include <string>
#include <vector>

#include "Factory.h"
#include "GameField.h"
#include "Robot.h"

class VisibilitySystem {
	friend class SaveSystem;
public:
	VisibilitySystem(GameField& field, const Factory& factory);

	void update(const Robot& player);
	bool isVisible(Position position, const Robot& player) const;
	bool isRememberedSpecial(Position position) const;
	bool isRememberedStatusCell(Position position) const;
	std::vector<std::string> getRememberedStatusNames(Position position) const;
	bool isFactoryDiscovered() const;

private:
	GameField& gameField;
	const Factory& robotFactory;
	std::vector<std::vector<bool>> rememberedSpecialCells;
	std::vector<std::vector<bool>> rememberedStatusCells;
	std::vector<std::vector<std::vector<std::string>>> rememberedStatusNames;
	bool factoryDiscovered;
};

#endif