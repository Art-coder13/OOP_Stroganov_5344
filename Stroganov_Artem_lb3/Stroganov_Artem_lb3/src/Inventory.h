#ifndef INVENTORY_H
#define INVENTORY_H

#include <map>
#include "ItemType.h"

class Robot;

class Inventory {
	friend class SaveSystem;
public:
	Inventory();
	void addItem(ItemType item);
	bool useItem(ItemType item, Robot& robot, int healthAmount, int energyAmount,
		int attackBonus, int attackTurns);
	int getCount(ItemType item) const;
	bool isEmpty() const;
	void copyFrom(const Inventory& source);

private:
	std::map<ItemType, int> items;
};

#endif