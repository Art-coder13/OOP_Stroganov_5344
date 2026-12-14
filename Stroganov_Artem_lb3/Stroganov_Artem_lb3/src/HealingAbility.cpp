#include "HealingAbility.h"

#include "Robot.h"
#include "ShieldStatus.h"

HealingAbility::HealingAbility(int cost, int amount, int increase) {
	energyCost = cost < 1 ? 1 : cost;
	healingAmount = amount < 1 ? 1 : amount;
	healingIncrease = increase < 1 ? 1 : increase;
}

std::unique_ptr<RobotAbility> HealingAbility::clone() const {
	return std::make_unique<HealingAbility>(*this);
}

AbilityType HealingAbility::getType() const { return AbilityType::Healing; }
std::string HealingAbility::getName() const { return "Лечение"; }
int HealingAbility::getEnergyCost() const { return energyCost; }

bool HealingAbility::use(Robot& owner, const std::vector<std::unique_ptr<Robot>>&, MovementSystem&, Position, std::string& message) {
	if (owner.consumeOverloadStatus() == true) {
		message = "Перегрузка не позволила использовать способность. Статус снят.";
		return false;
	}
	if (owner.spendEnergyForAbility(energyCost) == false) {
		message = "Не хватает энергии для способности.";
		return false;
	}

	int missingHealth = owner.getMaxHealth() - owner.getHealth();
	int shieldAmount = healingAmount - missingHealth;
	owner.heal(healingAmount);
	if (shieldAmount > 0) {
		owner.addStatus(std::make_unique<ShieldStatus>(shieldAmount));
		message = "Здоровье восстановлено. Избыток лечения стал щитом на " +
			std::to_string(shieldAmount) + " единиц.";
	} else {
		message = "Здоровье восстановлено на " + std::to_string(healingAmount) + " единиц.";
	}
	return true;
}

void HealingAbility::upgrade() {
	healingAmount = healingAmount + healingIncrease;
}