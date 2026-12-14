#ifndef AREA_ATTACK_ABILITY_H
#define AREA_ATTACK_ABILITY_H

#include "RobotAbility.h"

class AreaAttackAbility : public RobotAbility {
	friend class SaveSystem;
public:
	std::unique_ptr<RobotAbility> clone() const override;
	explicit AreaAttackAbility(int energyCost = 6, int radius = 1, int radiusIncrease = 1);

	AbilityType getType() const override;
	std::string getName() const override;
	int getEnergyCost() const override;
	bool use(Robot& owner, const std::vector<std::unique_ptr<Robot>>& robots, MovementSystem& movementSystem, Position target, std::string& message) override;
	void upgrade() override;

private:
	int energyCost;
	int attackRadius;
	int radiusIncrease;
};

#endif