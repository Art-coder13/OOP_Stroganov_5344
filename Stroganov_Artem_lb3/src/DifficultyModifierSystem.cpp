#include "DifficultyModifierSystem.h"
#include <memory>
#include <random>
#include "BurningStatus.h"
#include "GameConfig.h"
#include "OverloadStatus.h"
#include "Robot.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"

DifficultyModifierSystem::DifficultyModifierSystem() {
	enabledModifiers = {false, false, false, false};
	currentDifficultyLevel = 2;
	abilityUsedThisTurn = false;
}

void DifficultyModifierSystem::setModifiers(const std::array<bool, 4>& modifiers) {
	enabledModifiers = modifiers;
}

void DifficultyModifierSystem::setSettings(int difficultyLevel, const std::array<bool, 4>& modifiers) {
	currentDifficultyLevel = difficultyLevel < 1 || difficultyLevel > 3 ? 2 : difficultyLevel;
	enabledModifiers = modifiers;
}

int DifficultyModifierSystem::getDifficultyLevel() const {
	return currentDifficultyLevel;
}

const std::array<bool, 4>& DifficultyModifierSystem::getModifiers() const {
	return enabledModifiers;
}

bool DifficultyModifierSystem::canUseAbility() const {
	return enabledModifiers[0] == false || abilityUsedThisTurn == false;
}

void DifficultyModifierSystem::markAbilityUsed() {
	abilityUsedThisTurn = true;
}

void DifficultyModifierSystem::resetTurn() {
	abilityUsedThisTurn = false;
}

bool DifficultyModifierSystem::hasUsedAbilityThisTurn() const {
	return abilityUsedThisTurn;
}

void DifficultyModifierSystem::setAbilityUsedThisTurn(bool used) {
	abilityUsedThisTurn = used;
}

bool DifficultyModifierSystem::shouldApplyRandomStatus() const {
	return enabledModifiers[1];
}

bool DifficultyModifierSystem::shouldPreserveStatuses() const {
	return enabledModifiers[2];
}

bool DifficultyModifierSystem::canUpgradeAbilities() const {
	return enabledModifiers[3] == false;
}

bool DifficultyModifierSystem::applyRandomStatus(Robot& player, const GameConfig& config, std::mt19937& randomGenerator) const {
	if (shouldApplyRandomStatus() == false || player.isAlive() == false) {
		return false;
	}

	std::uniform_int_distribution<int> statusChoice(0, 3);
	int choice = statusChoice(randomGenerator);
	if (choice == 0) {
		player.addStatus(std::make_unique<SlowStatus>(config.getSlowTurns()));
	} else if (choice == 1) {
		player.addStatus(std::make_unique<OverloadStatus>());
	} else if (choice == 2) {
		player.addStatus(std::make_unique<BurningStatus>(config.getBurningTurns(), config.getBurningDamage()));
	} else {
		std::uniform_int_distribution<int> shieldValue(config.getShieldMin(), config.getShieldMax());
		player.addStatus(std::make_unique<ShieldStatus>(shieldValue(randomGenerator)));
	}
	return true;
}