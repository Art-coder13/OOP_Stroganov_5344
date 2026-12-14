#ifndef DIFFICULTY_MANAGER_H
#define DIFFICULTY_MANAGER_H

#include <random>

#include "DifficultySettings.h"
#include "GameConfig.h"

class DifficultyManager {
public:
	DifficultyManager();
	DifficultySettings createSettings(int difficultyLevel);
	void applyDifficulty(GameConfig& config, const DifficultySettings& settings) const;

private:
	std::mt19937 randomGenerator;
};

#endif