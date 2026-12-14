#include "Robot.h"
#include <cstddef>
#include "Inventory.h"

Robot::Robot(const std::string& name, Faction faction, Position position,
	int maxHealth, int attack, int maxEnergy, int speed,
	int visibilityRange) {
	botNameString = name;
	botFactionGroup = faction;
	botCurrentPos = position;

	botHpPoints = 1;
	botMaxHpPoints = 1;
	botAttackPower = 1;
	botEnergyPoints = 0;
	botMaxEnergyPoints = 0;
	botExp = 0;
	botExpLimitForRank = 15;
	botRankLevel = 1;
	botSpeedValue = 1;
	botViewRange = 1;
	temporaryAttackBonus = 0;
	temporaryAttackTurns = 0;
	isProcessingStatuses = false;
	friendlyHealValue = 8;
	experienceReward = 10;
	rankHealthIncrease = 5;
	rankAttackIncrease = 1;
	rankEnergyIncrease = 2;
	rankExperienceIncrease = 5;
	speedRankInterval = 2;

	setMaxHealth(maxHealth);
	setHealth(botMaxHpPoints);
	setAttack(attack);
	setMaxEnergy(maxEnergy);
	setEnergy(botMaxEnergyPoints);
	setSpeed(speed);
	setVisibilityRange(visibilityRange);

	if (faction == Faction::Player) {
		inventory = std::make_unique<Inventory>();
	}
}

Robot::~Robot() = default;

const std::string& Robot::getName() const { return botNameString; }
Robot::Faction Robot::getFaction() const { return botFactionGroup; }
Position Robot::getPosition() const { return botCurrentPos; }
int Robot::getHealth() const { return botHpPoints; }
int Robot::getMaxHealth() const { return botMaxHpPoints; }
int Robot::getAttack() const { return botAttackPower + temporaryAttackBonus; }
int Robot::getEnergy() const { return botEnergyPoints; }
int Robot::getMaxEnergy() const { return botMaxEnergyPoints; }
int Robot::getExperience() const { return botExp; }
int Robot::getExperienceForNextRank() const { return botExpLimitForRank; }
int Robot::getRank() const { return botRankLevel; }
int Robot::getSpeed() const { return botSpeedValue; }
int Robot::getVisibilityRange() const { return botViewRange; }
int Robot::getExperienceReward() const { return experienceReward; }

bool Robot::isAlive() const { return botHpPoints > 0; }

bool Robot::isFriendlyTo(const Robot& other) const {
	bool thisIsEnemy = (botFactionGroup == Faction::Enemy);
	bool otherIsEnemy = (other.botFactionGroup == Faction::Enemy);
	return thisIsEnemy == otherIsEnemy;
}

bool Robot::canMove() const {
	return isAlive() && !hasStatus(StatusType::Slow);
}

void Robot::setPosition(Position position) { botCurrentPos = position; }

void Robot::setHealth(int health) {
	int validatedHp = health;
	if (validatedHp < 0) validatedHp = 0;
	if (validatedHp > botMaxHpPoints) validatedHp = botMaxHpPoints;
	botHpPoints = validatedHp;
}

void Robot::setMaxHealth(int maxHealth) {
	botMaxHpPoints = maxHealth < 1 ? 1 : maxHealth;
	if (botHpPoints > botMaxHpPoints) botHpPoints = botMaxHpPoints;
}

void Robot::setAttack(int attack) {
	botAttackPower = attack < 1 ? 1 : attack;
}

void Robot::setEnergy(int energy) {
	int validatedEnergy = energy;
	if (validatedEnergy < 0) validatedEnergy = 0;
	if (validatedEnergy > botMaxEnergyPoints) validatedEnergy = botMaxEnergyPoints;
	botEnergyPoints = validatedEnergy;
}

void Robot::setMaxEnergy(int maxEnergy) {
	botMaxEnergyPoints = maxEnergy < 0 ? 0 : maxEnergy;
	if (botEnergyPoints > botMaxEnergyPoints) botEnergyPoints = botMaxEnergyPoints;
}

void Robot::setExperience(int experience) {
	botExp = experience < 0 ? 0 : experience;
}

void Robot::setExperienceForNextRank(int experienceForNextRank) {
	botExpLimitForRank = experienceForNextRank < 1 ? 1 : experienceForNextRank;
}

void Robot::setSpeed(int speed) {
	int validatedSpeed = speed;
	if (validatedSpeed < 1) validatedSpeed = 1;
	if (validatedSpeed > 10) validatedSpeed = 10;
	botSpeedValue = validatedSpeed;
}

void Robot::setVisibilityRange(int visibilityRange) {
	int validatedRange = visibilityRange;
	if (validatedRange < 1) validatedRange = 1;
	if (validatedRange > 12) validatedRange = 12;
	botViewRange = validatedRange;
}

void Robot::setGameSettings(int friendlyHeal, int experienceLimit, int experienceValue,
	int healthIncrease, int attackIncrease, int energyIncrease,
	int experienceIncrease, int speedIncreaseInterval) {
	friendlyHealValue = friendlyHeal > 0 ? friendlyHeal : 1;
	experienceReward = experienceValue > 0 ? experienceValue : 1;
	setExperienceForNextRank(experienceLimit);
	rankHealthIncrease = healthIncrease > 0 ? healthIncrease : 1;
	rankAttackIncrease = attackIncrease > 0 ? attackIncrease : 1;
	rankEnergyIncrease = energyIncrease >= 0 ? energyIncrease : 0;
	rankExperienceIncrease = experienceIncrease >= 0 ? experienceIncrease : 0;
	speedRankInterval = speedIncreaseInterval > 0 ? speedIncreaseInterval : 1;
}
void Robot::takeDamage(int damage) {
	if (damage <= 0 || !isAlive()) return;

	for (auto& status : statuses) {
		if (status->getType() == StatusType::Shield) {
			damage = status->absorbDamage(damage);
			break;
		}
	}
	if (damage > 0) setHealth(botHpPoints - damage);
	if (!isProcessingStatuses) removeExpiredStatuses();
}

void Robot::heal(int amount) {
	if (amount > 0 && isAlive()) setHealth(botHpPoints + amount);
}

void Robot::restoreEnergy(int amount) {
	if (amount > 0 && isAlive()) setEnergy(botEnergyPoints + amount);
}

bool Robot::interactWith(Robot& other) {
	if (!isAlive() || !other.isAlive()) return false;
	if (isFriendlyTo(other)) {
		other.heal(friendlyHealValue);
		return false;
	}
	other.takeDamage(getAttack());
	return !other.isAlive();
}

int Robot::gainExperience(int amount) {
	if (amount <= 0) return 0;
	botExp += amount;
	int ranksGained = 0;

	while (botExp >= botExpLimitForRank) {
		botExp -= botExpLimitForRank;
		++botRankLevel;
		++ranksGained;

		setMaxHealth(botMaxHpPoints + rankHealthIncrease);
		heal(rankHealthIncrease);
		setAttack(botAttackPower + rankAttackIncrease);
		setMaxEnergy(botMaxEnergyPoints + rankEnergyIncrease);
		restoreEnergy(rankEnergyIncrease);
		setExperienceForNextRank(botExpLimitForRank + rankExperienceIncrease);
		if (botRankLevel % speedRankInterval == 0) setSpeed(botSpeedValue + 1);
	}
	return ranksGained;
}

void Robot::addAbility(std::unique_ptr<RobotAbility> ability) {
	if (ability == nullptr || hasAbility(ability->getType())) return;
	abilities.push_back(std::move(ability));
}

bool Robot::hasAbility(AbilityType type) const {
	for (const auto& ability : abilities) {
		if (ability->getType() == type) return true;
	}
	return false;
}

RobotAbility* Robot::getAbility(AbilityType type) {
	for (const auto& ability : abilities) {
		if (ability->getType() == type) return ability.get();
	}
	return nullptr;
}

const std::vector<std::unique_ptr<RobotAbility>>& Robot::getAbilities() const {
	return abilities;
}

bool Robot::spendEnergyForAbility(int amount) {
	if (amount < 0 || botEnergyPoints < amount) return false;
	setEnergy(botEnergyPoints - amount);
	return true;
}

bool Robot::consumeOverloadStatus() {
	for (std::size_t i = 0; i < statuses.size(); ++i) {
		if (statuses[i]->blocksAbility()) {
			statuses.erase(statuses.begin() + static_cast<std::ptrdiff_t>(i));
			return true;
		}
	}
	return false;
}

void Robot::addStatus(std::unique_ptr<RobotStatus> status) {
	if (status == nullptr) return;
	removeExpiredStatuses();
	status->apply(*this);
	if (status->getType() == StatusType::ItemPickup || status->isExpired()) return;

	for (auto& currentStatus : statuses) {
		if (currentStatus->getType() == status->getType()) {
			currentStatus->combine(*status);
			return;
		}
	}
	statuses.push_back(std::move(status));
}

bool Robot::hasStatus(StatusType type) const {
	for (const auto& status : statuses) {
		if (status->getType() == type && !status->isExpired()) return true;
	}
	return false;
}

void Robot::processTurnStatuses() {
	isProcessingStatuses = true;
	for (auto& status : statuses) status->processTurn(*this);
	isProcessingStatuses = false;
	removeExpiredStatuses();
}

const std::vector<std::unique_ptr<RobotStatus>>& Robot::getStatuses() const {
	return statuses;
}

void Robot::removeExpiredStatuses() {
	std::size_t index = 0;
	while (index < statuses.size()) {
		if (statuses[index]->isExpired()) {
			statuses.erase(statuses.begin() + static_cast<std::ptrdiff_t>(index));
		} else {
			++index;
		}
	}
}

void Robot::addItem(ItemType item) {
	if (inventory != nullptr) inventory->addItem(item);
}

bool Robot::useItem(ItemType item, int healthAmount, int energyAmount,
	int attackBonus, int attackTurns) {
	if (inventory == nullptr) return false;
	return inventory->useItem(item, *this, healthAmount, energyAmount, attackBonus, attackTurns);
}

const Inventory* Robot::getInventory() const { return inventory.get(); }

void Robot::applyAttackBoost(int amount, int turns) {
	if (amount <= 0 || turns <= 0) return;
	temporaryAttackBonus += amount;
	temporaryAttackTurns = turns;
}

void Robot::copyProgressFrom(const Robot& source, bool preserveStatuses) {
	botHpPoints = source.botHpPoints;
	botMaxHpPoints = source.botMaxHpPoints;
	botAttackPower = source.botAttackPower;
	botMaxEnergyPoints = source.botMaxEnergyPoints;
	botEnergyPoints = source.botMaxEnergyPoints;
	botExp = source.botExp;
	botExpLimitForRank = source.botExpLimitForRank;
	botRankLevel = source.botRankLevel;
	botSpeedValue = source.botSpeedValue;
	botViewRange = source.botViewRange;
	abilities.clear();
	for (std::size_t i = 0; i < source.abilities.size(); i++) {
		abilities.push_back(source.abilities[i]->clone());
	}
	statuses.clear();
	if (preserveStatuses == true) {
		for (std::size_t i = 0; i < source.statuses.size(); i++) {
			statuses.push_back(source.statuses[i]->clone());
		}
	}
	if (source.inventory != nullptr) {
		if (inventory == nullptr) {
			inventory = std::make_unique<Inventory>();
		}
		inventory->copyFrom(*source.inventory);
	}
	temporaryAttackBonus = 0;
	temporaryAttackTurns = 0;
	friendlyHealValue = source.friendlyHealValue;
	experienceReward = source.experienceReward;
	rankHealthIncrease = source.rankHealthIncrease;
	rankAttackIncrease = source.rankAttackIncrease;
	rankEnergyIncrease = source.rankEnergyIncrease;
	rankExperienceIncrease = source.rankExperienceIncrease;
	speedRankInterval = source.speedRankInterval;
}

void Robot::processTemporaryEffects() {
	if (temporaryAttackTurns > 0) {
		--temporaryAttackTurns;
		if (temporaryAttackTurns == 0) temporaryAttackBonus = 0;
	}
}