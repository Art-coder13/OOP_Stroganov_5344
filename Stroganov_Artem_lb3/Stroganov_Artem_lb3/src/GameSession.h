#ifndef GAME_SESSION_H
#define GAME_SESSION_H
#include <cstddef>
#include <exception>
#include <memory>
#include <string>
#include "DifficultyManager.h"
#include "Game.h"
#include "GameConfig.h"
#include "GameRunner.h"
#include "InputSystem.h"
#include "LevelDefinition.h"
#include "LoggerBase.h"
#include "LogLevel.h"
#include "SaveSystem.h"

template <typename LevelGenerator, std::size_t LevelCount,
	typename RendererType, typename LoggerType>
class GameSession {
public:
	GameSession(const GameConfig& config, InputSystem& input,
		RendererType& renderer, LoggerType& logger)
		: baseConfig(config), gameInput(input), screenRenderer(renderer), eventLogger(logger) {}

	bool startNewGame() {
		DifficultySettings settings = difficultyManager.createSettings(gameInput.chooseDifficulty());
		eventLogger.log(LogLevel::ProgramInfo, "Запущена новая игра.");
		return runLevels(nullptr, 1, settings);
	}

	bool loadSavedGame(const std::string& fileName) {
		std::unique_ptr<Game> loadedGame = std::make_unique<Game>(baseConfig);
		std::size_t levelNumber = 1;
		std::string errorMessage;
		if (saveSystem.load(*loadedGame, fileName, levelNumber,
			LevelGenerator::campaignMode, errorMessage) == false) {
			screenRenderer.showMessage(errorMessage);
			eventLogger.log(LogLevel::ProgramError, errorMessage);
			gameInput.waitForEnter(false);
			return false;
		}
		eventLogger.log(LogLevel::ProgramInfo, "Загружена сохранённая игра из " + fileName + ".");
		screenRenderer.showMessage("Игра загружена из " + fileName + ".");
		gameInput.waitForEnter(false);
		DifficultySettings settings = difficultyManager.createSettings(loadedGame->getDifficultyLevel());
		settings.modifiers = loadedGame->getDifficultyModifiers();
		return runLevels(std::move(loadedGame), levelNumber, settings);
	}

private:
	GameConfig baseConfig;
	InputSystem& gameInput;
	RendererType& screenRenderer;
	LoggerType& eventLogger;
	LevelGenerator levelGenerator;
	DifficultyManager difficultyManager;
	SaveSystem saveSystem;

	bool runLevels(std::unique_ptr<Game> currentGame, std::size_t levelNumber,
		DifficultySettings settings) {
		std::unique_ptr<Game> previousGame;
		while (true) {
			if (currentGame == nullptr) {
				try {
					LevelDefinition level = levelGenerator.createLevel(levelNumber, baseConfig);
					difficultyManager.applyDifficulty(level.config, settings);
					currentGame = std::make_unique<Game>(level.config, level.layout);
					currentGame->setDifficultySettings(settings.difficultyLevel, settings.modifiers);
					if (previousGame != nullptr) {
						currentGame->copyPlayerProgressFrom(*previousGame, currentGame->shouldPreserveStatusesBetweenLevels());
						currentGame->refreshVisibility();
					} else {
						currentGame->setStartingAbility(gameInput.chooseStartingAbility());
					}
					eventLogger.log(LogLevel::ProgramInfo, "Начат уровень " + std::to_string(levelNumber) + ".");
				} catch (const std::exception& error) {
					std::string message = "Не удалось создать уровень " + std::to_string(levelNumber) + ": " + error.what();
					screenRenderer.showMessage(message);
					eventLogger.log(LogLevel::ProgramError, message);
					return false;
				}
			}
			currentGame->setLogger(&eventLogger);
			GameRunner runner(*currentGame, gameInput, screenRenderer,saveSystem, eventLogger, levelNumber, 
                LevelGenerator::campaignMode, LevelGenerator::isInfinite ? "inf" : std::to_string(LevelCount));
			runner.run();
			settings = difficultyManager.createSettings(currentGame->getDifficultyLevel());
			settings.modifiers = currentGame->getDifficultyModifiers();

			Game::State gameState = currentGame->getState();
			if (gameState == Game::State::Won) {
				eventLogger.log(LogLevel::ProgramInfo,
					"Уровень " + std::to_string(levelNumber) + " завершён победой.");
				if (LevelGenerator::isInfinite == false && levelNumber >= LevelCount) {
					screenRenderer.showMessage("Кампания завершена! Все уровни пройдены.");
					eventLogger.log(LogLevel::ProgramInfo, "Игрок прошёл все уровни кампании.");
					gameInput.waitForEnter();
					return false;
				}
				previousGame = std::move(currentGame);
				levelNumber = levelNumber + 1;
				continue;
			}
			if (gameState == Game::State::Lost) {
				eventLogger.log(LogLevel::ProgramInfo, "Игра завершилась поражением игрока.");
			}
			if (gameState == Game::State::Quit) {
				eventLogger.log(LogLevel::ProgramInfo, "Программа завершена командой выхода из игры.");
				return true;
			}
			return false;
		}
	}
};

#endif