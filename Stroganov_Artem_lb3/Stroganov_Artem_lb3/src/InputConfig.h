#ifndef INPUT_CONFIG_H
#define INPUT_CONFIG_H

#include <map>
#include <string>
#include "GameCommand.h"

class InputConfig {
public:
	InputConfig();
	bool loadFromFile(const std::string& fileName, std::string& errorMessage);
	GameCommand::Type commandForKey(char key) const;

private:
	std::map<char, GameCommand::Type> keyBindings;
	void setDefaultControls();
	bool getCommandByName(const std::string& name, GameCommand::Type& command) const;
};

#endif