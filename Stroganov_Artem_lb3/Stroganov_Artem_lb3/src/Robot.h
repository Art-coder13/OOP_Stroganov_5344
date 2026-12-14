#ifndef ROBOT_H
#define ROBOT_H

#include <memory>
#include <string>
#include <vector>

#include "AbilityType.h"
#include "ItemType.h"
#include "Position.h"
#include "RobotAbility.h"
#include "RobotStatus.h"

class Inventory;

class Robot {
	friend class SaveSystem;
public:
	enum class Faction {
		Player,
		Ally,
		Enemy
	};

	Robot(const std::string& name, Faction faction, Position position,
		int maxHealth, int attack, int maxEnergy, int speed,
		int visibilityRange);
	~Robot();

	const std::string& getName() const;
	Faction getFaction() const;
	Position getPosition() const;
	int getHealth() const;
	int getMaxHealth() const;
	int getAttack() const;
	int getEnergy() const;
	int getMaxEnergy() const;
	int getExperience() const;
	int getExperienceForNextRank() const;
	int getRank() const;
	int getSpeed() const;
	int getVisibilityRange() const;
	int getExperienceReward() const;

	bool isAlive() const;
	bool isFriendlyTo(const Robot& other) const;
	bool canMove() const;

	void setPosition(Position position);
	void setHealth(int health);
	void setMaxHealth(int maxHealth);
	void setAttack(int attack);
	void setEnergy(int energy);
	void setMaxEnergy(int maxEnergy);
	void setExperience(int experience);
	void setExperienceForNextRank(int experienceForNextRank);
	void setSpeed(int speed);
	void setVisibilityRange(int visibilityRange);
	void setGameSettings(int friendlyHeal, int experienceLimit, int experienceReward,
		int healthIncrease, int attackIncrease, int energyIncrease,
		int experienceIncrease, int speedIncreaseInterval);

	void takeDamage(int damage);
	void heal(int amount);
	void restoreEnergy(int amount);
	bool interactWith(Robot& other);
	int gainExperience(int amount);

	void addAbility(std::unique_ptr<RobotAbility> ability);
	bool hasAbility(AbilityType type) const;
	RobotAbility* getAbility(AbilityType type);
	const std::vector<std::unique_ptr<RobotAbility>>& getAbilities() const;
	bool spendEnergyForAbility(int amount);
	bool consumeOverloadStatus();

	void addStatus(std::unique_ptr<RobotStatus> status);
	bool hasStatus(StatusType type) const;
	void processTurnStatuses();
	const std::vector<std::unique_ptr<RobotStatus>>& getStatuses() const;

	void addItem(ItemType item);
	bool useItem(ItemType item, int healthAmount, int energyAmount,
		int attackBonus, int attackTurns);
	const Inventory* getInventory() const;
	void applyAttackBoost(int amount, int turns);
	void processTemporaryEffects();
	void copyProgressFrom(const Robot& source, bool preserveStatuses);

private:
	std::string botNameString;
	Faction botFactionGroup;
	Position botCurrentPos;
	int botHpPoints;
	int botMaxHpPoints;
	int botAttackPower;
	int botEnergyPoints;
	int botMaxEnergyPoints;
	int botExp;
	int botExpLimitForRank;
	int botRankLevel;
	int botSpeedValue;
	int botViewRange;

	std::vector<std::unique_ptr<RobotAbility>> abilities;
	std::vector<std::unique_ptr<RobotStatus>> statuses;
	std::unique_ptr<Inventory> inventory;
	int temporaryAttackBonus;
	int temporaryAttackTurns;
	bool isProcessingStatuses;
	int friendlyHealValue;
	int experienceReward;
	int rankHealthIncrease;
	int rankAttackIncrease;
	int rankEnergyIncrease;
	int rankExperienceIncrease;
	int speedRankInterval;

	void removeExpiredStatuses();
};

#endif