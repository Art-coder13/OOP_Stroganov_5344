#include "SlowStatus.h"

SlowStatus::SlowStatus(int turns) {
    turnsLeft = turns < 1 ? 1 : turns;
    isNew = true;
}

std::unique_ptr<RobotStatus> SlowStatus::clone() const {
    return std::make_unique<SlowStatus>(*this);
}

StatusType SlowStatus::getType() const { return StatusType::Slow; }
std::string SlowStatus::getName() const { return "Замедление"; }
std::string SlowStatus::getDescription() const {
    return getName() + " (осталось ходов: " + std::to_string(turnsLeft) + ")";
}
void SlowStatus::apply(Robot&) {}

void SlowStatus::processTurn(Robot&) {
    if (isNew) {
        isNew = false;
    } else if (turnsLeft > 0) {
        --turnsLeft;
    }
}

bool SlowStatus::isExpired() const { return turnsLeft <= 0; }
int SlowStatus::getTurnsLeft() const { return turnsLeft; }
bool SlowStatus::blocksAbility() const { return false; }
int SlowStatus::absorbDamage(int damage) { return damage; }

void SlowStatus::combine(const RobotStatus& other) {
    const SlowStatus* slow = dynamic_cast<const SlowStatus*>(&other);
    if (slow != nullptr) {
        turnsLeft += slow->turnsLeft;
    }
}

