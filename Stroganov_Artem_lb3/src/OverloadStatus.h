#ifndef OVERLOAD_STATUS_H
#define OVERLOAD_STATUS_H

#include "RobotStatus.h"

class OverloadStatus : public RobotStatus {
	friend class SaveSystem;
public:
	std::unique_ptr<RobotStatus> clone() const override;
	OverloadStatus();

	StatusType getType() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	void apply(Robot& robot) override;
	void processTurn(Robot& robot) override;
	bool isExpired() const override;
	bool blocksAbility() const override;
	int absorbDamage(int damage) override;
	void combine(const RobotStatus& other) override;
};

#endif