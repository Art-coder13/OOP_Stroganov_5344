#ifndef LEVEL_DEFINITION_H
#define LEVEL_DEFINITION_H

#include <string>
#include <vector>
#include "GameConfig.h"

struct LevelDefinition {
	GameConfig config;
	std::vector<std::string> layout;
	bool isFixed = false;
};

#endif