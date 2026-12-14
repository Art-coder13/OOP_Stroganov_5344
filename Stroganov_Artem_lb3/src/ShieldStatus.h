#ifndef SHIELD_STATUS_H
#define SHIELD_STATUS_H

#include "RobotStatus.h"

class ShieldStatus : public RobotStatus {
	friend class SaveSystem;
public:
	std::unique_ptr<RobotStatus> clone() const override;
	explicit ShieldStatus(int strength = 5);
	StatusType getType() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	void apply(Robot& robot) override;
	void processTurn(Robot& robot) override;
	bool isExpired() const override;
	bool blocksAbility() const override;
	int absorbDamage(int damage) override;
	void combine(const RobotStatus& other) override;
	int getStrength() const;

private:
	int shieldPoints;
};

#endif