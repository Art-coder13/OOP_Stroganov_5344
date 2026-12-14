#include "BurningStatus.h"

#include "Robot.h"

BurningStatus::BurningStatus(int turns, int damage) {
	turnsLeft = turns < 1 ? 1 : turns;
	damagePerTurn = damage < 1 ? 1 : damage;
	isNew = true;
}

std::unique_ptr<RobotStatus> BurningStatus::clone() const {
	return std::make_unique<BurningStatus>(*this);
}

StatusType BurningStatus::getType() const { return StatusType::Burning; }
std::string BurningStatus::getName() const { return "Горение"; }

std::string BurningStatus::getDescription() const {
	return getName() + " (" + std::to_string(turnsLeft) + " ход., " + std::to_string(damagePerTurn) + " урона за ход)";
}

void BurningStatus::apply(Robot&) {}

void BurningStatus::processTurn(Robot& robot) {
	if (isNew == true) {
		isNew = false;
		return;
	}
	if (turnsLeft > 0 && robot.isAlive() == true) {
		robot.takeDamage(damagePerTurn);
		turnsLeft = turnsLeft - 1;
	}
}

bool BurningStatus::isExpired() const {
	if (turnsLeft <= 0) {
		return true;
	}
	return false;
}

int BurningStatus::getTurnsLeft() const { return turnsLeft; }
int BurningStatus::getDamagePerTurn() const { return damagePerTurn; }
bool BurningStatus::blocksAbility() const { return false; }
int BurningStatus::absorbDamage(int damage) { return damage; }

void BurningStatus::combine(const RobotStatus& other) {
	const BurningStatus* burning = dynamic_cast<const BurningStatus*>(&other);
	if (burning != nullptr) {
		turnsLeft = turnsLeft + burning->turnsLeft;
	}
}