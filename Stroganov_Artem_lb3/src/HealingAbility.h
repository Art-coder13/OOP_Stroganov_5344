#ifndef HEALING_ABILITY_H
#define HEALING_ABILITY_H

#include "RobotAbility.h"

class HealingAbility : public RobotAbility {
	friend class SaveSystem;
public:
	std::unique_ptr<RobotAbility> clone() const override;
	HealingAbility(int energyCost = 6, int healingAmount = 10, int healingUpgrade = 5);
	AbilityType getType() const override;
	std::string getName() const override;
	int getEnergyCost() const override;
	bool use(Robot& owner, const std::vector<std::unique_ptr<Robot>>& robots, MovementSystem& movementSystem, Position target, std::string& message) override;
	void upgrade() override;

private:
	int energyCost;
	int healingAmount;
	int healingIncrease;
};

#endif