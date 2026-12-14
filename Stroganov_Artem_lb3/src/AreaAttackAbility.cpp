#include "AreaAttackAbility.h"
#include <cstdlib>
#include "OverloadStatus.h"
#include "Robot.h"

AreaAttackAbility::AreaAttackAbility(int cost, int radius, int increase) {
	energyCost = cost < 1 ? 1 : cost;
	attackRadius = radius < 1 ? 1 : radius;
	radiusIncrease = increase < 1 ? 1 : increase;
}

std::unique_ptr<RobotAbility> AreaAttackAbility::clone() const {
	return std::make_unique<AreaAttackAbility>(*this);
}

AbilityType AreaAttackAbility::getType() const { return AbilityType::AreaAttack; }
std::string AreaAttackAbility::getName() const { return "Удар вокруг"; }
int AreaAttackAbility::getEnergyCost() const { return energyCost; }

bool AreaAttackAbility::use(Robot& owner, const std::vector<std::unique_ptr<Robot>>& robots, MovementSystem&, Position, std::string& message) {
	if (owner.consumeOverloadStatus() == true) {
		message = "Перегрузка не позволила использовать способность. Статус снят.";
		return false;
	}
	if (owner.spendEnergyForAbility(energyCost) == false) {
		message = "Не хватает энергии для способности.";
		return false;
	}
	int hitCount = 0;
	int defeatedCount = 0;
	for (size_t i = 0; i < robots.size(); i++) {
		Robot* target = robots[i].get();
		if (target == &owner || target->isAlive() == false || owner.isFriendlyTo(*target) == true) {
			continue;
		}
		Position ownerPosition = owner.getPosition();
		Position targetPosition = target->getPosition();
		int distance = std::abs(ownerPosition.x - targetPosition.x) + std::abs(ownerPosition.y - targetPosition.y);
		if (distance > attackRadius) {
			continue;
		}
		bool wasAlive = target->isAlive();
		target->takeDamage(owner.getAttack());
		if (target->isAlive() == true) {
			target->addStatus(std::make_unique<OverloadStatus>());
		}
		hitCount = hitCount + 1;
		if (wasAlive == true && target->isAlive() == false) {
			defeatedCount = defeatedCount + 1;
			if (owner.getFaction() != Robot::Faction::Enemy && target->getFaction() == Robot::Faction::Enemy) {
				owner.gainExperience(owner.getExperienceReward());
			}
		}
	}
	if (hitCount == 0) {
		message = "Удар вокруг применён, но рядом нет роботов.";
	} else {
		message = "Удар вокруг задел роботов: " + std::to_string(hitCount) + ". Уничтожено: " + std::to_string(defeatedCount) + ". На выживших наложена перегрузка.";
	}
	return true;
}

void AreaAttackAbility::upgrade() {
	attackRadius = attackRadius + radiusIncrease;
}