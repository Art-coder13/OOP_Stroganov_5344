#include "TeleportationAbility.h"
#include <cstdlib>
#include "MovementSystem.h"
#include "Robot.h"

TeleportationAbility::TeleportationAbility(int cost, int range, int decrease) {
	energyCost = cost < 1 ? 1 : cost;
	teleportRange = range < 1 ? 1 : range;
	energyDecrease = decrease < 1 ? 1 : decrease;
}

std::unique_ptr<RobotAbility> TeleportationAbility::clone() const {
	return std::make_unique<TeleportationAbility>(*this);
}

AbilityType TeleportationAbility::getType() const { return AbilityType::Teleportation; }
std::string TeleportationAbility::getName() const { return "Телепортация"; }
int TeleportationAbility::getEnergyCost() const { return energyCost; }

bool TeleportationAbility::use(Robot& owner, const std::vector<std::unique_ptr<Robot>>&,
	MovementSystem& movementSystem, Position target, std::string& message) {
	if (owner.consumeOverloadStatus()) {
		message = "Перегрузка не позволила использовать способность. Статус снят.";
		return false;
	}
	Position current = owner.getPosition();
	int distance = std::abs(current.x - target.x) + std::abs(current.y - target.y);
	if (!owner.canMove()) {
		message = "Робот не может телепортироваться из-за замедления.";
		return false;
	}
	if (distance > teleportRange || distance == 0) {
		message = "Клетка находится за пределами радиуса телепортации.";
		return false;
	}
	if (!movementSystem.isPositionAvailable(target)) {
		message = "Нельзя телепортироваться: клетка занята или непроходима.";
		return false;
	}
	if (!owner.spendEnergyForAbility(energyCost)) {
		message = "Не хватает энергии для способности.";
		return false;
	}

	MovementSystem::Result result = movementSystem.teleportRobot(owner, target);
	message = result.message;
	return result.moved;
}

void TeleportationAbility::upgrade() {
	energyCost -= energyDecrease;
	if (energyCost < 1) energyCost = 1;
}