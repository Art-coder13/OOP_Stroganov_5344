#include "ShieldStatus.h"

ShieldStatus::ShieldStatus(int strength) {
	shieldPoints = strength < 1 ? 1 : strength;
}

std::unique_ptr<RobotStatus> ShieldStatus::clone() const {
	return std::make_unique<ShieldStatus>(*this);
}

StatusType ShieldStatus::getType() const { return StatusType::Shield; }
std::string ShieldStatus::getName() const { return "Щит"; }
std::string ShieldStatus::getDescription() const {
	return getName() + " (осталось " + std::to_string(shieldPoints) + " HP щита)";
}
void ShieldStatus::apply(Robot&) {}
void ShieldStatus::processTurn(Robot&) {}
bool ShieldStatus::isExpired() const {
	if (shieldPoints <= 0) {
		return true;
	}
	return false;
}
bool ShieldStatus::blocksAbility() const { return false; }

int ShieldStatus::absorbDamage(int damage) {
	if (damage <= 0 || shieldPoints <= 0) return damage;
	if (damage <= shieldPoints) {
		shieldPoints -= damage;
		return 0;
	}
	int remainingDamage = damage - shieldPoints;
	shieldPoints = 0;
	return remainingDamage;
}

void ShieldStatus::combine(const RobotStatus& other) {
	const ShieldStatus* shield = dynamic_cast<const ShieldStatus*>(&other);
	if (shield != nullptr) {
		shieldPoints += shield->shieldPoints;
	}
}

int ShieldStatus::getStrength() const { return shieldPoints; }