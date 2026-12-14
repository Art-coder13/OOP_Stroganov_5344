#ifndef DIFFICULTY_SETTINGS_H
#define DIFFICULTY_SETTINGS_H

#include <array>

struct DifficultySettings {
	int difficultyLevel = 2;
	double enemyStrengthMultiplier = 1.0;
	std::array<bool, 4> modifiers = {false, false, false, false};
};

#endif