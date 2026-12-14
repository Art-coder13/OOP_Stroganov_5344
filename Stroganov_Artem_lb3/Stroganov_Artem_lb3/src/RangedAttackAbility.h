#ifndef RANGED_ATTACK_ABILITY_H
#define RANGED_ATTACK_ABILITY_H
#include "RobotAbility.h"

class RangedAttackAbility : public RobotAbility {
	friend class SaveSystem;
public:
	std::unique_ptr<RobotAbility> clone() const override;
	RangedAttackAbility(int energyCost = 7, int damage = 8, int attackRange = 3,
		int burningTurns = 2, int burningDamage = 3, int damageUpgrade = 4);
	AbilityType getType() const override;
	std::string getName() const override;
	int getEnergyCost() const override;
	bool use(Robot& owner, const std::vector<std::unique_ptr<Robot>>& robots,
		MovementSystem& movementSystem, Position target, std::string& message) override;
	void upgrade() override;

private:
	int energyCost;
	int damage;
	int attackRange;
	int burningTurns;
	int burningDamage;
	int damageUpgrade;
};

#endif