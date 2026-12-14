#include "DifficultyManager.h"
#include <algorithm>
#include <vector>

DifficultyManager::DifficultyManager() {
	randomGenerator = std::mt19937(std::random_device{}());
}

DifficultySettings DifficultyManager::createSettings(int difficultyLevel) {
	DifficultySettings result;
	result.difficultyLevel = difficultyLevel < 1 || difficultyLevel > 3 ? 2 : difficultyLevel;
	if (result.difficultyLevel == 1) {
		result.enemyStrengthMultiplier = 0.8;
	} else if (result.difficultyLevel == 3) {
		result.enemyStrengthMultiplier = 1.35;
	}

	std::vector<int> availableModifiers = {0, 1, 2, 3};
	std::shuffle(availableModifiers.begin(), availableModifiers.end(), randomGenerator);
	int count = result.difficultyLevel - 1;
	for (int i = 0; i < count; i++) {
		result.modifiers[static_cast<std::size_t>(availableModifiers[static_cast<std::size_t>(i)])] = true;
	}
	return result;
}

void DifficultyManager::applyDifficulty(GameConfig& config, const DifficultySettings& settings) const {
	config.applyDifficultyMultiplier(settings.enemyStrengthMultiplier);
}