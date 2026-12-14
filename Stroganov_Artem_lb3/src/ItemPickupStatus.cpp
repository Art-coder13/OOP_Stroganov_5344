#include "ItemPickupStatus.h"
#include "Robot.h"

ItemPickupStatus::ItemPickupStatus(ItemType item) : itemType(item) {}

std::unique_ptr<RobotStatus> ItemPickupStatus::clone() const {
    return std::make_unique<ItemPickupStatus>(*this);
}

StatusType ItemPickupStatus::getType() const { return StatusType::ItemPickup; }

std::string ItemPickupStatus::getName() const {
    if (itemType == ItemType::HealthKit) return "Аптечка";
    if (itemType == ItemType::EnergyCell) return "Энергобатарея";
    return "Усилитель атаки";
}

std::string ItemPickupStatus::getDescription() const {
    return getName();
}

void ItemPickupStatus::apply(Robot& robot) {
    if (robot.getFaction() == Robot::Faction::Player) {
        robot.addItem(itemType);
    }
}

void ItemPickupStatus::processTurn(Robot&) {}
bool ItemPickupStatus::isExpired() const { return true; }
bool ItemPickupStatus::blocksAbility() const { return false; }
int ItemPickupStatus::absorbDamage(int damage) { return damage; }
void ItemPickupStatus::combine(const RobotStatus&) {}