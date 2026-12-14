#include "GameRunner.h"
#include "AbilityType.h"
#include "Game.h"
#include "GameCommand.h"
#include "InputSystem.h"
#include "ItemType.h"
#include "LogLevel.h"
#include "LoggerBase.h"
#include "Position.h"
#include "Renderer.h"
#include "SaveSystem.h"

GameRunner::GameRunner(Game& game, InputSystem& input, Renderer& renderer,
	SaveSystem& saveSystem, LoggerBase& logger, std::size_t& levelNumber,
	const std::string& campaignMode, const std::string& levelCount) {
	targetGameInstance = &game;
	gameInputReader = &input;
	screenRenderer = &renderer;
	gameSaveSystem = &saveSystem;
	eventLogger = &logger;
	currentLevelNumber = &levelNumber;
	currentCampaignMode = campaignMode;
	currentLevelCount = levelCount;
	targetGameInstance->setLogger(eventLogger);
}

void GameRunner::run() {
	while (targetGameInstance->getState() == Game::State::Playing) {
		screenRenderer->draw(*targetGameInstance, *currentLevelNumber, currentLevelCount);
		GameCommand command = gameInputReader->readCommand();
		if (command.type == GameCommand::Type::Help) {
			screenRenderer->showHelp();
			gameInputReader->waitForEnter();
			continue;
		}
		if (command.type == GameCommand::Type::View) {
			screenRenderer->switchMode();
			continue;
		}
		if (command.type == GameCommand::Type::Ability) {
			AbilityType abilityType = gameInputReader->chooseAbility(targetGameInstance->getPlayer());
			Position target = targetGameInstance->getPlayer().getPosition();
			if (abilityType == AbilityType::RangedAttack || abilityType == AbilityType::Teleportation) {
				if (gameInputReader->readTargetPosition(target) == false) {
					continue;
				}
			}
			targetGameInstance->usePlayerAbility(abilityType, target);
			targetGameInstance->refreshVisibility();
			handleRankRewards();
			continue;
		}
		if (command.type == GameCommand::Type::Item) {
			ItemType item;
			if (gameInputReader->chooseItem(targetGameInstance->getPlayer(), item) == true) {
				targetGameInstance->usePlayerItem(item);
			}
			continue;
		}
		if (command.type == GameCommand::Type::Save) {
			std::string fileName = gameInputReader->readSaveFileName();
			std::string errorMessage;
			if (eventLogger != nullptr) {
				eventLogger->log(LogLevel::ProgramInfo, "Попытка сохранить игру в " + fileName + ".");
			}
			if (gameSaveSystem != nullptr && currentLevelNumber != nullptr &&
				gameSaveSystem->save(*targetGameInstance, fileName, *currentLevelNumber,
					currentCampaignMode, errorMessage) == true) {
				screenRenderer->showMessage("Игра сохранена в " + fileName + ".");
				if (eventLogger != nullptr) {
					eventLogger->log(LogLevel::ProgramInfo, "Сохранение игры: " + fileName);
				}
			} else {
				screenRenderer->showMessage(errorMessage);
				if (eventLogger != nullptr) {
					eventLogger->log(LogLevel::ProgramError, errorMessage);
				}
			}
			gameInputReader->waitForEnter(false);
			continue;
		}
		if (command.type == GameCommand::Type::Load) {
			std::string fileName = gameInputReader->readSaveFileName();
			std::string errorMessage;
			if (eventLogger != nullptr) {
				eventLogger->log(LogLevel::ProgramInfo, "Попытка загрузить игру из " + fileName + ".");
			}
			if (gameSaveSystem != nullptr && currentLevelNumber != nullptr && 
                gameSaveSystem->load(*targetGameInstance, fileName, *currentLevelNumber, currentCampaignMode, errorMessage) == true) {
				targetGameInstance->setLogger(eventLogger);
				screenRenderer->showMessage("Игра загружена из " + fileName + ".");
				if (eventLogger != nullptr) {
					eventLogger->log(LogLevel::ProgramInfo, "Загрузка игры: " + fileName);
				}
			} else {
				screenRenderer->showMessage(errorMessage);
				if (eventLogger != nullptr) {
					eventLogger->log(LogLevel::ProgramError, errorMessage);
				}
			}
			gameInputReader->waitForEnter(false);
			continue;
		}
		if (command.type == GameCommand::Type::Menu || command.type == GameCommand::Type::Quit) {
			targetGameInstance->processCommand(command);
			if (eventLogger != nullptr) {
				if (command.type == GameCommand::Type::Menu) {
					eventLogger->log(LogLevel::ProgramInfo, "Игрок вернулся в главное меню.");
				} else {
					eventLogger->log(LogLevel::ProgramInfo, "Игрок завершил программу командой выхода.");
				}
			}
			break;
		}

		targetGameInstance->processCommand(command);
		if (targetGameInstance->getState() == Game::State::Playing) {
			targetGameInstance->refreshVisibility();
		}
		if (eventLogger != nullptr && command.type != GameCommand::Type::Invalid) {
			eventLogger->log(LogLevel::GameInfo, "Завершён ход игрока. " + targetGameInstance->getLastMessage());
		} else if (eventLogger != nullptr && command.type == GameCommand::Type::Invalid) {
			eventLogger->log(LogLevel::GameError, targetGameInstance->getLastMessage());
		}
		handleRankRewards();
	}

	screenRenderer->draw(*targetGameInstance, *currentLevelNumber, currentLevelCount);
}

void GameRunner::handleRankRewards() {
	while (targetGameInstance->getPendingRankRewards() > 0) {
		AbilityReward reward = gameInputReader->chooseRankReward(
			targetGameInstance->getPlayer(), targetGameInstance->canUpgradeAbilities());
		if (targetGameInstance->applyRankReward(reward) == false) {
			break;
		}
	}
}