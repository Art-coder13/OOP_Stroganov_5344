#include "CustomRenderer.h"

#include <fstream>

CustomRenderer::CustomRenderer() = default;

bool CustomRenderer::loadConfig(const std::string& fileName, std::string& warning) {
	std::ifstream inputFile(fileName);
	if (inputFile.is_open() == false) {
		warning = "Не удалось открыть " + fileName + ". Используется стандартная визуализация.";
		displayValues.clear();
		return false;
	}

	std::map<std::string, std::string> loadedValues;
	std::string line;
	while (std::getline(inputFile, line)) {
		if (line.empty() == true || line[0] == '#') {
			continue;
		}
		std::size_t separator = line.find('=');
		if (separator == std::string::npos || separator == 0 || separator + 1 >= line.size()) {
			warning = "Некорректная строка в " + fileName + ". Используется стандартная визуализация.";
			displayValues.clear();
			return false;
		}
		std::string key = line.substr(0, separator);
		std::string value = line.substr(separator + 1);
		if (loadedValues.count(key) > 0) {
			warning = "Повтор параметра в " + fileName + ". Используется стандартная визуализация.";
			displayValues.clear();
			return false;
		}
		loadedValues[key] = value;
	}
	displayValues = loadedValues;
	warning.clear();
	return true;
}

std::string CustomRenderer::getSymbol(const std::string& key, const std::string& defaultSymbol) const {
	std::map<std::string, std::string>::const_iterator value = displayValues.find(key);
	if (value == displayValues.end()) {
		return defaultSymbol;
	}
	return value->second;
}

std::string CustomRenderer::getCellColor(const std::string& key, const std::string& defaultColor) const {
	std::map<std::string, std::string>::const_iterator value = displayValues.find(key);
	if (value == displayValues.end()) {
		return defaultColor;
	}
	if (value->second.find("\033[") == 0) {
		return value->second;
	}
	if (value->second.find("\\033[") == 0) {
		return "\033[" + value->second.substr(5);
	}
	return "\033[" + value->second + "m";
}