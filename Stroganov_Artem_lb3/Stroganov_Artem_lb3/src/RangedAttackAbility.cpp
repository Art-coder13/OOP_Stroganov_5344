#include "RangedAttackAbility.h"
#include <cstdlib>
#include "BurningStatus.h"
#include "Robot.h"

RangedAttackAbility::RangedAttackAbility(int cost, int damageValue, int range, int turns, int burnDamage, int damageIncrease) {
	energyCost = cost < 1 ? 1 : cost;
	damage = damageValue < 1 ? 1 : damageValue;
	attackRange = range < 1 ? 1 : range;
	burningTurns = turns < 1 ? 1 : turns;
	burningDamage = burnDamage < 1 ? 1 : burnDamage;
	damageUpgrade = damageIncrease < 1 ? 1 : damageIncrease;
}

std::unique_ptr<RobotAbility> RangedAttackAbility::clone() const {
	return std::make_unique<RangedAttackAbility>(*this);
}

AbilityType RangedAttackAbility::getType() const { return AbilityType::RangedAttack; }
std::string RangedAttackAbility::getName() const { return "Дальний удар"; }
int RangedAttackAbility::getEnergyCost() const { return energyCost; }

bool RangedAttackAbility::use(Robot& owner,
	const std::vector<std::unique_ptr<Robot>>& robots,
	MovementSystem&, Position targetPosition, std::string& message) {
	if (owner.consumeOverloadStatus()) {
		message = "Перегрузка не позволила использовать способность. Статус снят.";
		return false;
	}
	Robot* target = nullptr;
	for (std::size_t i = 0; i < robots.size(); i++) {
		Robot* current = robots[i].get();
		if (current->isAlive() && current->getPosition() == targetPosition) {
			target = current;
			break;
		}
	}

	if (target == nullptr || target == &owner || owner.isFriendlyTo(*target)) {
		message = "В этой клетке нет подходящего противника.";
		return false;
	}

	Position ownerPosition = owner.getPosition();
	int distance = std::abs(ownerPosition.x - targetPosition.x) +
		std::abs(ownerPosition.y - targetPosition.y);
	if (distance > attackRange) {
		message = "Цель находится дальше трёх клеток.";
		return false;
	}
	if (!owner.spendEnergyForAbility(energyCost)) {
		message = "Не хватает энергии для способности.";
		return false;
	}

	bool wasAlive = target->isAlive();
	target->takeDamage(damage);
	if (target->isAlive()) {
		target->addStatus(std::make_unique<BurningStatus>(burningTurns, burningDamage));
	}
	if (wasAlive && !target->isAlive() && owner.getFaction() != Robot::Faction::Enemy) {
		owner.gainExperience(owner.getExperienceReward());
	}

	message = "Дальний удар нанесён. Урон: " + std::to_string(damage) + ".";
	if (target->isAlive()) {
		message += " На цель наложено горение.";
	} else {
		message += " Противник уничтожен.";
	}
	return true;
}

void RangedAttackAbility::upgrade() {
	damage += damageUpgrade;
}