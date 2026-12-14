#ifndef DIFFICULTY_MODIFIER_SYSTEM_H
#define DIFFICULTY_MODIFIER_SYSTEM_H

#include <array>
#include <random>

class GameConfig;
class Robot;

class DifficultyModifierSystem {
public:
	DifficultyModifierSystem();
	void setModifiers(const std::array<bool, 4>& modifiers);
	void setSettings(int difficultyLevel, const std::array<bool, 4>& modifiers);
	int getDifficultyLevel() const;
	const std::array<bool, 4>& getModifiers() const;
	bool canUseAbility() const;
	void markAbilityUsed();
	void resetTurn();
	bool hasUsedAbilityThisTurn() const;
	void setAbilityUsedThisTurn(bool used);
	bool shouldApplyRandomStatus() const;
	bool shouldPreserveStatuses() const;
	bool canUpgradeAbilities() const;
	bool applyRandomStatus(Robot& player, const GameConfig& config, std::mt19937& randomGenerator) const;
private:
	std::array<bool, 4> enabledModifiers;
	int currentDifficultyLevel;
	bool abilityUsedThisTurn;
};

#endif