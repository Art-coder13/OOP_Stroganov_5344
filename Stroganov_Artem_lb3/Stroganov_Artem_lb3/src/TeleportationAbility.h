#ifndef TELEPORTATION_ABILITY_H
#define TELEPORTATION_ABILITY_H
#include "RobotAbility.h"

class TeleportationAbility : public RobotAbility {
	friend class SaveSystem;
public:
	std::unique_ptr<RobotAbility> clone() const override;
	explicit TeleportationAbility(int energyCost = 8, int range = 5, int energyDecrease = 1);

	AbilityType getType() const override;
	std::string getName() const override;
	int getEnergyCost() const override;
	bool use(Robot& owner, const std::vector<std::unique_ptr<Robot>>& robots,
		MovementSystem& movementSystem, Position target, std::string& message) override;
	void upgrade() override;

private:
	int energyCost;
	int teleportRange;
	int energyDecrease;
};

#endif