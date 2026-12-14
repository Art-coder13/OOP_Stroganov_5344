#include "InputConfig.h"
#include <cctype>
#include <fstream>
#include <set>
#include <sstream>

InputConfig::InputConfig() {
	setDefaultControls();
}

bool InputConfig::loadFromFile(const std::string& fileName, std::string& errorMessage) {
	std::ifstream inputFile(fileName);
	if (!inputFile.is_open()) {
		setDefaultControls();
		errorMessage = "Не удалось открыть " + fileName + ". Используется управление по умолчанию.";
		return false;
	}

	std::map<char, GameCommand::Type> loadedBindings;
	std::set<GameCommand::Type> loadedCommands;
	std::string line;
	while (std::getline(inputFile, line)) {
		std::istringstream lineStream(line);
		char key;
		std::string commandName;
		if (!(lineStream >> key) || key == '#') {
			continue;
		}
		if (!(lineStream >> commandName)) {
			setDefaultControls();
			errorMessage = "Некорректная строка в " + fileName + ". Используется управление по умолчанию.";
			return false;
		}
		std::string extraText;
		if (lineStream >> extraText) {
			setDefaultControls();
			errorMessage = "Лишние данные в файле " + fileName + ". Используется управление по умолчанию.";
			return false;
		}
		key = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
		GameCommand::Type command;
		if (!getCommandByName(commandName, command) || loadedBindings.count(key) > 0 ||
			loadedCommands.count(command) > 0) {
			setDefaultControls();
			errorMessage = "В файле " + fileName + " есть неизвестная команда или повтор клавиши/команды. "
				"Используется управление по умолчанию.";
			return false;
		}
		loadedBindings[key] = command;
		loadedCommands.insert(command);
	}

	const std::set<GameCommand::Type> requiredCommands = {
		GameCommand::Type::Up, GameCommand::Type::Down, GameCommand::Type::Left,
		GameCommand::Type::Right, GameCommand::Type::Wait, GameCommand::Type::Help,
		GameCommand::Type::Quit, GameCommand::Type::Ability, GameCommand::Type::Item,
		GameCommand::Type::View, GameCommand::Type::Save, GameCommand::Type::Load,
		GameCommand::Type::Menu
	};
	if (loadedCommands != requiredCommands) {
		setDefaultControls();
		errorMessage = "В файле " + fileName + " должны быть назначены все команды. Используется управление по умолчанию.";
		return false;
	}
	keyBindings = loadedBindings;
	errorMessage.clear();
	return true;
}

GameCommand::Type InputConfig::commandForKey(char key) const {
	key = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
	std::map<char, GameCommand::Type>::const_iterator binding = keyBindings.find(key);
	if (binding == keyBindings.end()) {
		return GameCommand::Type::Invalid;
	}
	return binding->second;
}

void InputConfig::setDefaultControls() {
	keyBindings.clear();
	keyBindings['w'] = GameCommand::Type::Up;
	keyBindings['s'] = GameCommand::Type::Down;
	keyBindings['a'] = GameCommand::Type::Left;
	keyBindings['d'] = GameCommand::Type::Right;
	keyBindings['e'] = GameCommand::Type::Wait;
	keyBindings['h'] = GameCommand::Type::Help;
	keyBindings['q'] = GameCommand::Type::Quit;
	keyBindings['f'] = GameCommand::Type::Ability;
	keyBindings['i'] = GameCommand::Type::Item;
	keyBindings['v'] = GameCommand::Type::View;
	keyBindings['k'] = GameCommand::Type::Save;
	keyBindings['l'] = GameCommand::Type::Load;
	keyBindings['m'] = GameCommand::Type::Menu;
}

bool InputConfig::getCommandByName(const std::string& name, GameCommand::Type& command) const {
	if (name == "up") {
		command = GameCommand::Type::Up;
	} else if (name == "down") {
		command = GameCommand::Type::Down;
	} else if (name == "left") {
		command = GameCommand::Type::Left;
	} else if (name == "right") {
		command = GameCommand::Type::Right;
	} else if (name == "wait") {
		command = GameCommand::Type::Wait;
	} else if (name == "help") {
		command = GameCommand::Type::Help;
	} else if (name == "quit") {
		command = GameCommand::Type::Quit;
	} else if (name == "ability") {
		command = GameCommand::Type::Ability;
	} else if (name == "item") {
		command = GameCommand::Type::Item;
	} else if (name == "view") {
		command = GameCommand::Type::View;
	} else if (name == "save") {
		command = GameCommand::Type::Save;
	} else if (name == "load") {
		command = GameCommand::Type::Load;
	} else if (name == "menu") {
		command = GameCommand::Type::Menu;
	} else {
		return false;
	}
	return true;
}