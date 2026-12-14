#ifndef GAME_RUNNER_H
#define GAME_RUNNER_H

#include <cstddef>
#include <string>

class Game;
class InputSystem;
class Renderer;
class SaveSystem;
class LoggerBase;

class GameRunner {
public:
	GameRunner(Game& game, InputSystem& input, Renderer& renderer,
		SaveSystem& saveSystem, LoggerBase& logger, std::size_t& levelNumber,
		const std::string& campaignMode, const std::string& levelCount);
	void run();

private:
	Game* targetGameInstance;
	InputSystem* gameInputReader;
	Renderer* screenRenderer;
	SaveSystem* gameSaveSystem;
	LoggerBase* eventLogger;
	std::size_t* currentLevelNumber;
	std::string currentCampaignMode;
	std::string currentLevelCount;
	void handleRankRewards();
};

#endif