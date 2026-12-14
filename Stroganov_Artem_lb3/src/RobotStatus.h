#ifndef ROBOT_STATUS_H
#define ROBOT_STATUS_H

#include <memory>
#include <string>

class Robot;

enum class StatusType {
	Slow,
	Overload,
	Burning,
	Shield,
	ItemPickup
};

class RobotStatus {
public:
	virtual ~RobotStatus() = 0;
	virtual std::unique_ptr<RobotStatus> clone() const = 0;
	virtual StatusType getType() const = 0;
	virtual std::string getName() const = 0;
	virtual std::string getDescription() const = 0;
	virtual void apply(Robot& robot) = 0;
	virtual void processTurn(Robot& robot) = 0;
	virtual bool isExpired() const = 0;
	virtual bool blocksAbility() const = 0;
	virtual int absorbDamage(int damage) = 0;
	virtual void combine(const RobotStatus& other) = 0;
};

#endif