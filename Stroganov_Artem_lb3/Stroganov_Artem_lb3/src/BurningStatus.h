#ifndef BURNING_STATUS_H
#define BURNING_STATUS_H

#include "RobotStatus.h"

class BurningStatus : public RobotStatus {
	friend class SaveSystem;
public:
	std::unique_ptr<RobotStatus> clone() const override;
	BurningStatus(int turns = 2, int damage = 3);

	StatusType getType() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	void apply(Robot& robot) override;
	void processTurn(Robot& robot) override;
	bool isExpired() const override;
	bool blocksAbility() const override;
	int absorbDamage(int damage) override;
	void combine(const RobotStatus& other) override;
	int getTurnsLeft() const;
	int getDamagePerTurn() const;

private:
	int turnsLeft;
	int damagePerTurn;
	bool isNew;
};

#endif