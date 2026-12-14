#ifndef INFINITE_LEVEL_GENERATOR_H
#define INFINITE_LEVEL_GENERATOR_H

#include "RandomLevelGenerator.h"

class InfiniteLevelGenerator {
public:
	static constexpr bool isInfinite = true;
	static constexpr const char* campaignMode = "Infinite";
	LevelDefinition createLevel(std::size_t levelNumber, const GameConfig& baseConfig) const {
		RandomLevelGenerator generator;
		return generator.createLevel(levelNumber, baseConfig);
	}
};

#endif