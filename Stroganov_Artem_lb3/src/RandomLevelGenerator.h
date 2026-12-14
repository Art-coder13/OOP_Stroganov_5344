#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H
#include <algorithm>
#include <cstddef>
#include "LevelDefinition.h"

class RandomLevelGenerator {
public:
	static constexpr bool isInfinite = false;
	static constexpr const char* campaignMode = "Random";

	LevelDefinition createLevel(std::size_t levelNumber, const GameConfig& baseConfig) const {
		LevelDefinition result;
		std::size_t rawIncrease = levelNumber > 0 ? levelNumber - 1 : 0;
		int levelIncrease = static_cast<int>(std::min<std::size_t>(rawIncrease, 100000));
		result.config = baseConfig.forLevel(levelIncrease);
		return result;
	}
};

#endif