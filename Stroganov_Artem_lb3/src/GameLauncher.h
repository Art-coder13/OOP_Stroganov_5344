#ifndef GAME_LAUNCHER_H
#define GAME_LAUNCHER_H

#include <string>

#include "FixedLevelGenerator.h"
#include "GameConfig.h"
#include "GameSession.h"
#include "InfiniteLevelGenerator.h"
#include "InputSystem.h"
#include "LogLevel.h"
#include "RandomLevelGenerator.h"
#include "SaveSystem.h"

template <typename RendererType, typename LoggerType>
class GameLauncher {
public:
	GameLauncher(const GameConfig& config, InputSystem& input,
		RendererType& renderer, LoggerType& logger)
		: gameConfig(config), gameInput(input), screenRenderer(renderer), eventLogger(logger) {}

	void run() {
		screenRenderer.showWelcome(gameInput.getConfigWarning());
		bool loggingConfigured = false;
		SaveSystem saveSystem;
		while (true) {
			int menuAction = gameInput.chooseMainMenuAction();
			if (menuAction == 0) {
				if (loggingConfigured == true) {
					eventLogger.log(LogLevel::ProgramInfo, "Программа завершена из главного меню.");
				}
				return;
			}
			if (menuAction != 1 && menuAction != 2) {
				screenRenderer.showMessage("Неизвестный пункт меню.");
				continue;
			}
			if (loggingConfigured == false) {
				eventLogger.setEnabledMask(gameInput.chooseLogLevelMask());
				if (gameInput.getConfigWarning().empty() == false) {
					eventLogger.log(LogLevel::ProgramError, gameInput.getConfigWarning());
				}
				eventLogger.log(LogLevel::ProgramInfo, "Запущено главное меню.");
				loggingConfigured = true;
			}
			if (menuAction == 1) {
				int gameMode = gameInput.chooseGameMode();
				if (startNewCampaign(gameMode) == true) {
					return;
				}
			} else if (menuAction == 2) {
				std::string fileName = gameInput.readSaveFileName();
				std::string campaignMode;
				std::string errorMessage;
				eventLogger.log(LogLevel::ProgramInfo, "Попытка загрузить игру из " + fileName + ".");
				if (saveSystem.getCampaignMode(fileName, campaignMode, errorMessage) == false) {
					screenRenderer.showMessage(errorMessage);
					eventLogger.log(LogLevel::ProgramError, errorMessage);
					gameInput.waitForEnter(false);
					continue;
				}
				if (loadCampaign(campaignMode, fileName) == true) {
					return;
				}
			}
		}
	}

private:
	bool startNewCampaign(int gameMode) {
		if (gameMode == 1) {
			GameSession<FixedLevelGenerator, 3, RendererType, LoggerType> session(
				gameConfig, gameInput, screenRenderer, eventLogger);
			return session.startNewGame();
		}
		if (gameMode == 2) {
			GameSession<RandomLevelGenerator, 5, RendererType, LoggerType> session(
				gameConfig, gameInput, screenRenderer, eventLogger);
			return session.startNewGame();
		}
		GameSession<InfiniteLevelGenerator, 0, RendererType, LoggerType> session(
			gameConfig, gameInput, screenRenderer, eventLogger);
		return session.startNewGame();
	}

	bool loadCampaign(const std::string& campaignMode, const std::string& fileName) {
		if (campaignMode == "Fixed") {
			GameSession<FixedLevelGenerator, 3, RendererType, LoggerType> session(
				gameConfig, gameInput, screenRenderer, eventLogger);
			return session.loadSavedGame(fileName);
		}
		if (campaignMode == "Random") {
			GameSession<RandomLevelGenerator, 5, RendererType, LoggerType> session(
				gameConfig, gameInput, screenRenderer, eventLogger);
			return session.loadSavedGame(fileName);
		}
		GameSession<InfiniteLevelGenerator, 0, RendererType, LoggerType> session(
			gameConfig, gameInput, screenRenderer, eventLogger);
		return session.loadSavedGame(fileName);
	}

	GameConfig gameConfig;
	InputSystem& gameInput;
	RendererType& screenRenderer;
	LoggerType& eventLogger;
};

#endif