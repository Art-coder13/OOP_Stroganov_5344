#include "FixedLevelGenerator.h"
#include <fstream>
#include <stdexcept>

FixedLevelGenerator::FixedLevelGenerator(const std::string& directory) {
	levelsDirectory = directory;
}

LevelDefinition FixedLevelGenerator::createLevel(std::size_t levelNumber) const {
	if (levelNumber < 1 || levelNumber > getLevelCount()) {
		throw std::out_of_range("Номер фиксированного уровня находится вне диапазона.");
	}
	LevelDefinition result;
	std::string number = std::to_string(levelNumber);
	std::string configFileName = levelsDirectory + "/level_" + number + ".cfg";
	std::string mapFileName = levelsDirectory + "/level_" + number + ".map";
	std::string warning;
	if (result.config.loadFromFile(configFileName, warning) == false) {
		throw std::runtime_error(warning);
	}

	std::ifstream mapFile(mapFileName);
	if (mapFile.is_open() == false) {
		throw std::runtime_error("Не удалось открыть карту " + mapFileName + ".");
	}

	std::string line;
	while (std::getline(mapFile, line)) {
		if (line.empty() == false && line.back() == '\r') {
			line.pop_back();
		}
		result.layout.push_back(line);
	}
	if (result.layout.size() != static_cast<std::size_t>(result.config.getMapHeight())) {
		throw std::runtime_error("Карта фиксированного уровня имеет неверную высоту.");
	}
	for (std::size_t i = 0; i < result.layout.size(); i++) {
		if (result.layout[i].size() != static_cast<std::size_t>(result.config.getMapWidth())) {
			throw std::runtime_error("Карта фиксированного уровня имеет неверную ширину.");
		}
	}
	result.isFixed = true;
	return result;
}

LevelDefinition FixedLevelGenerator::createLevel(std::size_t levelNumber, const GameConfig&) const {
	return createLevel(levelNumber);
}

std::size_t FixedLevelGenerator::getLevelCount() const {
	return 3;
}