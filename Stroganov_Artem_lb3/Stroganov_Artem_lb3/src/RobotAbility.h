#ifndef ROBOT_ABILITY_H
#define ROBOT_ABILITY_H

#include <memory>
#include <string>
#include <vector>

#include "AbilityType.h"
#include "Position.h"

class Robot;
class MovementSystem;

class RobotAbility {
public:
	virtual ~RobotAbility() = 0;
	virtual std::unique_ptr<RobotAbility> clone() const = 0;
	virtual AbilityType getType() const = 0;
	virtual std::string getName() const = 0;
	virtual int getEnergyCost() const = 0;
	virtual bool use(Robot& owner, const std::vector<std::unique_ptr<Robot>>& robots, MovementSystem& movementSystem, Position target, std::string& message) = 0;
	virtual void upgrade() = 0;
};

#endif