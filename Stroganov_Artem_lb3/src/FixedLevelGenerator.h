#ifndef FIXED_LEVEL_GENERATOR_H
#define FIXED_LEVEL_GENERATOR_H
#include <cstddef>
#include <string>
#include "LevelDefinition.h"

class FixedLevelGenerator {
public:
	static constexpr bool isInfinite = false;
	static constexpr const char* campaignMode = "Fixed";
	explicit FixedLevelGenerator(const std::string& directory = "levels");
	LevelDefinition createLevel(std::size_t levelNumber) const;
	LevelDefinition createLevel(std::size_t levelNumber, const GameConfig& baseConfig) const;
	std::size_t getLevelCount() const;

private:
	std::string levelsDirectory;
};

#endif