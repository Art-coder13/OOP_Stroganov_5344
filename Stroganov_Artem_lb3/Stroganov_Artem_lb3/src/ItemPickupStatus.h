#ifndef ITEM_PICKUP_STATUS_H
#define ITEM_PICKUP_STATUS_H

#include "ItemType.h"
#include "RobotStatus.h"

class ItemPickupStatus : public RobotStatus {
	friend class SaveSystem;
public:
	std::unique_ptr<RobotStatus> clone() const override;
	explicit ItemPickupStatus(ItemType item);

	StatusType getType() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	void apply(Robot& robot) override;
	void processTurn(Robot& robot) override;
	bool isExpired() const override;
	bool blocksAbility() const override;
	int absorbDamage(int damage) override;
	void combine(const RobotStatus& other) override;

private:
	ItemType itemType;
};

#endif