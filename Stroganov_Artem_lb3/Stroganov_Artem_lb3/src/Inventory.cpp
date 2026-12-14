#include "Inventory.h"
#include "Robot.h"

Inventory::Inventory() {}

void Inventory::addItem(ItemType item) {
	items[item]++;
}

bool Inventory::useItem(ItemType item, Robot& robot, int healthAmount, int energyAmount,
	int attackBonus, int attackTurns) {
	if (getCount(item) == 0 || !robot.isAlive()) return false;

	if (item == ItemType::HealthKit) {
		if (robot.getHealth() == robot.getMaxHealth()) return false;
		robot.heal(healthAmount);
	} else if (item == ItemType::EnergyCell) {
		if (robot.getEnergy() == robot.getMaxEnergy()) return false;
		robot.restoreEnergy(energyAmount);
	} else if (item == ItemType::AttackBoost) {
		robot.applyAttackBoost(attackBonus, attackTurns);
	}

	items[item]--;
	return true;
}

int Inventory::getCount(ItemType item) const {
	auto found = items.find(item);
	if (found == items.end()) return 0;
	return found->second;
}

void Inventory::copyFrom(const Inventory& source) {
	items = source.items;
}

bool Inventory::isEmpty() const {
	for (const auto& item : items) {
		if (item.second > 0) return false;
	}
	return true;
}