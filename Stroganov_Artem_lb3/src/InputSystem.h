#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H

#include <string>
#include "AbilityType.h"
#include "GameCommand.h"
#include "InputConfig.h"
#include "ItemType.h"
#include "Position.h"

class Robot;

class InputSystem {
public:
	GameCommand readCommand() const;
	void waitForEnter(bool clearPendingInput = true) const;
	bool loadConfig(const std::string& fileName);
	const std::string& getConfigWarning() const;
	void addConfigWarning(const std::string& warning);
	AbilityType chooseStartingAbility() const;
	AbilityType chooseAbility(const Robot& robot) const;
	bool readTargetPosition(Position& position) const;
	bool chooseItem(const Robot& robot, ItemType& item) const;
	AbilityReward chooseRankReward(const Robot& robot) const;
	AbilityReward chooseRankReward(const Robot& robot, bool allowUpgrade) const;
	int chooseMainMenuAction() const;
	int chooseGameMode() const;
	int chooseDifficulty() const;
	int chooseLogLevelMask() const;
	std::string readSaveFileName() const;

private:
	InputConfig inputConfig;
	std::string configWarning;
};

#endif