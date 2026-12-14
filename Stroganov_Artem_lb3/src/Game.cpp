#include "Game.h"
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include "AreaAttackAbility.h"
#include "HealingAbility.h"
#include "RangedAttackAbility.h"
#include "TeleportationAbility.h"

Game::Game(int width, int height, int factorySpawnInterval)
	: Game(GameConfig(width, height, factorySpawnInterval)) {}

Game::Game(const GameConfig& config)
	: Game(config, std::vector<std::string>()) {}

Game::Game(const GameConfig& config, const std::vector<std::string>& fixedLayout)
	: gameConfig(config),
	  currentGameField(config.getMapWidth(), config.getMapHeight(),
		config.getCellOneStatusChance(), config.getCellTwoStatusChance(), config.getItemStatusChance(),
		config.getSlowTurns(), config.getBurningTurns(), config.getBurningDamage(),
		config.getShieldMin(), config.getShieldMax(),
		config.getWallTerrainChance(), config.getSlowTerrainChance(),
		config.getSlowCostMin(), config.getSlowCostMax(), fixedLayout.empty()),
	  botSpawningFactory(Position{config.getMapWidth() / 2 - 1, config.getMapHeight() / 2 - 1},
		config.getFactorySpawnInterval(), config.getFactoryMaxSpawns()),
	  visibilitySystem(currentGameField, botSpawningFactory),
	  movementSystem(currentGameField, botSpawningFactory, allGameRobots),
	  mainPlayerPointer(nullptr),
	  currentTurnCounter(1),
	  totalEnemiesCount(0),
	  totalAlliesCount(0),
	  turnsSinceAllySpawn(0),
	  pendingRankRewards(0),
	  currentGameState(State::Playing),
	  gameNotificationText(),
	  abilityRandomGenerator(std::random_device{}()),
	  difficultyModifierSystem(),
	  isFixedLayout(fixedLayout.empty() == false),
	  gameEventLogger() {
	if (fixedLayout.empty() == false) {
		currentGameField.applyLayout(fixedLayout);
	}
	prepareStartPositions();

	allGameRobots.push_back(std::make_unique<Robot>(
		"Player", Robot::Faction::Player, Position{1, 1},
		config.getPlayerHealth(), config.getPlayerAttack(), config.getPlayerEnergy(),
		config.getPlayerSpeed(), config.getPlayerVisibility()));
	mainPlayerPointer = allGameRobots.back().get();
	mainPlayerPointer->setGameSettings(config.getFriendlyHealAmount(), config.getInitialExperienceForRank(),
		config.getExperiencePerEnemy(), config.getRankHealthIncrease(), config.getRankAttackIncrease(),
		config.getRankEnergyIncrease(), config.getRankExperienceIncrease(), config.getSpeedRankInterval());

	addAlly("Ally-1", Position{3, 2});
	addAlly("Ally-2", Position{2, 3});
	addAlly("Ally-3", Position{4, 1});

	addEnemy("Enemy-1", Position{config.getMapWidth() - 2, config.getMapHeight() - 2}, config.getEnemyHealth(), config.getEnemyAttack());
	addEnemy("Enemy-2", Position{config.getMapWidth() - 2, 1}, config.getEnemyHealth(), config.getEnemyAttack());
	addEnemy("Enemy-3", Position{1, config.getMapHeight() - 2}, config.getEnemyHealth(), config.getEnemyAttack());
	visibilitySystem.update(*mainPlayerPointer);
}

void Game::prepareStartPositions() {
	int width = currentGameField.getWidth();
	int height = currentGameField.getHeight();
	Position factoryPosition = botSpawningFactory.getTopLeft();

	for (int y = factoryPosition.y; y < factoryPosition.y + 2; ++y) {
		for (int x = factoryPosition.x; x < factoryPosition.x + 2; ++x) {
			Position position{x, y};
			if (isFixedLayout == true) {
				if (currentGameField.getCell(position).isPassable() == false) {
					throw std::invalid_argument("Клетки завода должны быть проходимыми на фиксированной карте.");
				}
			} else {
				currentGameField.makeCellNormalAndPassable(position);
				currentGameField.getCell(position).clearStatuses();
			}
		}
	}

	std::vector<Position> startPositions = {
		{1, 1}, {width - 2, height - 2}, {width - 2, 1},
		{1, height - 2}, {3, 2}, {2, 3}, {4, 1}
	};
	for (std::size_t i = 0; i < startPositions.size(); i++) {
		Position position = startPositions[i];
		if (currentGameField.isInside(position) == true && botSpawningFactory.contains(position) == false) {
			if (isFixedLayout == true) {
				if (currentGameField.getCell(position).isPassable() == false) {
					throw std::invalid_argument("Стартовые клетки должны быть проходимыми на фиксированной карте.");
				}
			} else {
				currentGameField.makeCellNormalAndPassable(position);
			}
		}
	}

	std::vector<Position> gates = {
		{2, 1}, {1, 2}, {width - 3, height - 2}, {width - 2, height - 3},
		{width - 3, 1}, {width - 2, 2}, {2, height - 2}, {1, height - 3}
	};
	for (std::size_t i = 0; i < gates.size(); i++) {
		Position position = gates[i];
		if (currentGameField.isInside(position) == true && botSpawningFactory.contains(position) == false) {
			if (isFixedLayout == true) {
				if (currentGameField.getCell(position).isPassable() == false) {
					throw std::invalid_argument("Проходы должны быть проходимыми на фиксированной карте.");
				}
			} else {
				currentGameField.makeCellNormalAndPassable(position);
			}
		}
	}

	std::vector<Position> factoryAdjacentPositions = botSpawningFactory.getAdjacentPositions();
	for (std::size_t i = 0; i < factoryAdjacentPositions.size(); i++) {
		Position position = factoryAdjacentPositions[i];
		if (currentGameField.isInside(position) == true &&
			position.x > 0 && position.y > 0 &&
			position.x < width - 1 && position.y < height - 1) {
			if (isFixedLayout == true) {
				if (currentGameField.getCell(position).isPassable() == false) {
					throw std::invalid_argument("Клетки рядом с заводом должны быть проходимыми на фиксированной карте.");
				}
			} else {
				currentGameField.makeCellNormalAndPassable(position);
			}
		}
	}

	std::vector<Position> blockedPositions;
	for (int y = factoryPosition.y; y < factoryPosition.y + 2; ++y) {
		for (int x = factoryPosition.x; x < factoryPosition.x + 2; ++x) {
			Position position;
			position.x = x;
			position.y = y;
			blockedPositions.push_back(position);
		}
	}

	std::vector<Position> importantPositions = startPositions;
	for (std::size_t i = 0; i < factoryAdjacentPositions.size(); i++) {
		importantPositions.push_back(factoryAdjacentPositions[i]);
	}

	Position startPosition;
	startPosition.x = 1;
	startPosition.y = 1;
	if (isFixedLayout == false) {
		currentGameField.ensureConnected(startPosition, importantPositions, blockedPositions);
	}
}

void Game::addEnemy(const std::string& name, Position position, int health, int attack) {
	allGameRobots.push_back(std::make_unique<Robot>(name, Robot::Faction::Enemy,
		position, health, attack, gameConfig.getEnemyEnergy(),
		gameConfig.getEnemySpeed(), gameConfig.getEnemyVisibility()));
	Robot& enemy = *allGameRobots.back();
	enemy.setGameSettings(gameConfig.getFriendlyHealAmount(), gameConfig.getInitialExperienceForRank(),
		gameConfig.getExperiencePerEnemy(), gameConfig.getRankHealthIncrease(), gameConfig.getRankAttackIncrease(),
		gameConfig.getRankEnergyIncrease(), gameConfig.getRankExperienceIncrease(), gameConfig.getSpeedRankInterval());
	for (int rank = 1; rank < gameConfig.getEnemyInitialRank(); rank++) {
		enemy.gainExperience(enemy.getExperienceForNextRank());
	}
	std::uniform_int_distribution<int> abilityChoice(0, 1);
	if (abilityChoice(abilityRandomGenerator) == 0) {
		addAbilityToRobot(enemy, AbilityType::Healing);
	} else {
		addAbilityToRobot(enemy, AbilityType::Teleportation);
	}
	totalEnemiesCount = totalEnemiesCount + 1;
}

void Game::addAlly(const std::string& name, Position position) {
	allGameRobots.push_back(std::make_unique<Robot>(name, Robot::Faction::Ally,
		position, gameConfig.getAllyHealth(), gameConfig.getAllyAttack(),
		gameConfig.getAllyEnergy(), gameConfig.getAllySpeed(), gameConfig.getAllyVisibility()));
	allGameRobots.back()->setGameSettings(gameConfig.getFriendlyHealAmount(), gameConfig.getInitialExperienceForRank(),
		gameConfig.getExperiencePerEnemy(), gameConfig.getRankHealthIncrease(), gameConfig.getRankAttackIncrease(),
		gameConfig.getRankEnergyIncrease(), gameConfig.getRankExperienceIncrease(), gameConfig.getSpeedRankInterval());
	totalAlliesCount = totalAlliesCount + 1;
}

int Game::countLivingAllies() const {
	int livingAllies = 0;
	for (std::size_t i = 0; i < allGameRobots.size(); i++) {
		Robot* robotPointer = allGameRobots[i].get();
		if (robotPointer->getFaction() == Robot::Faction::Ally && robotPointer->isAlive() == true) {
			livingAllies = livingAllies + 1;
		}
	}
	return livingAllies;
}

void Game::spawnAllyIfNeeded() {
	if (countLivingAllies() >= gameConfig.getMaxActiveAllies()) {
		turnsSinceAllySpawn = 0;
		return;
	}

	turnsSinceAllySpawn = turnsSinceAllySpawn + 1;
	if (turnsSinceAllySpawn < gameConfig.getAllySpawnInterval()) {
		return;
	}
	turnsSinceAllySpawn = 0;

	Position playerPosition = mainPlayerPointer->getPosition();
	for (int distance = 1; distance <= 4; ++distance) {
		for (int y = 1; y < currentGameField.getHeight() - 1; ++y) {
			for (int x = 1; x < currentGameField.getWidth() - 1; ++x) {
				Position candidate;
				candidate.x = x;
				candidate.y = y;

				int currentDistance = std::abs(x - playerPosition.x) + std::abs(y - playerPosition.y);
				if (currentDistance != distance || movementSystem.isPositionAvailable(candidate) == false) {
					continue;
				}

				std::string allyName = "Ally-" + std::to_string(totalAlliesCount + 1);
				addAlly(allyName, candidate);
				gameNotificationText = "К тебе присоединился союзный робот: " + allyName + ".";
				return;
			}
		}
	}
}

void Game::processCommand(GameCommand command) {
	if (currentGameState != State::Playing) {
		return;
	}

	if (command.type == GameCommand::Type::Quit) {
		currentGameState = State::Quit;
		gameNotificationText = "Вы вышли из игры.";
		return;
	}
	if (command.type == GameCommand::Type::Menu) {
		currentGameState = State::Menu;
		gameNotificationText = "Вы вернулись в главное меню.";
		return;
	}
	if (command.type == GameCommand::Type::Help ||
		command.type == GameCommand::Type::Ability ||
		command.type == GameCommand::Type::Item ||
		command.type == GameCommand::Type::View) {
		return;
	}
	if (command.type == GameCommand::Type::Invalid) {
		gameNotificationText = "Неизвестная команда. Нажми h, чтобы посмотреть управление.";
		return;
	}

	performPlayerCommand(command);
	if (mainPlayerPointer->isAlive() == false) {
		currentGameState = State::Lost;
		gameNotificationText = "Твой робот уничтожен.";
		return;
	}

	performComputerTurns();
	if (mainPlayerPointer->isAlive() == false) {
		currentGameState = State::Lost;
		gameNotificationText = "Твой робот уничтожен.";
		return;
	}

	finishTurn();
}

void Game::performPlayerCommand(GameCommand command) {
	Position direction;
	direction.x = 0;
	direction.y = 0;

	switch (command.type) {
		case GameCommand::Type::Up:
			direction.y = -1;
			break;
		case GameCommand::Type::Down:
			direction.y = 1;
			break;
		case GameCommand::Type::Left:
			direction.x = -1;
			break;
		case GameCommand::Type::Right:
			direction.x = 1;
			break;
		case GameCommand::Type::Wait:
			gameNotificationText = "Ты решил пропустить действие.";
			return;
		default:
			return;
	}

	Position oldPosition = mainPlayerPointer->getPosition();
	MovementSystem::Result result = movementSystem.moveRobot(*mainPlayerPointer, direction);
	gameNotificationText = result.message;
	pendingRankRewards = pendingRankRewards + result.ranksGained;
	if (result.moved == true) {
		Position newPosition = mainPlayerPointer->getPosition();
		gameEventLogger.log(LogLevel::GameInfo, mainPlayerPointer->getName() + " переместился из (" +
			std::to_string(oldPosition.x) + ", " + std::to_string(oldPosition.y) + ") в (" +
			std::to_string(newPosition.x) + ", " + std::to_string(newPosition.y) + ").");
	} else if (result.interacted == true) {
		gameEventLogger.log(LogLevel::GameInfo, result.message);
	} else {
		gameEventLogger.log(LogLevel::GameError, result.message);
	}
}

void Game::performComputerTurns() {
	for (std::size_t i = 0; i < allGameRobots.size(); i++) {
		Robot* robot = allGameRobots[i].get();
		if (robot->isAlive() == false || robot == mainPlayerPointer) {
			continue;
		}

		if (robot->getFaction() == Robot::Faction::Enemy) {
			performEnemyTurn(*robot);
		} else {
			performAllyTurn(*robot);
		}

		if (mainPlayerPointer->isAlive() == false) {
			return;
		}
	}
}

void Game::performEnemyTurn(Robot& enemy) {
	Robot* target = enemyAI.chooseTarget(enemy, allGameRobots);
	if (target == nullptr) {
		return;
	}

	RobotAbility* healing = enemy.getAbility(AbilityType::Healing);
	if (healing != nullptr && enemy.getHealth() <= enemy.getMaxHealth() / 2) {
		std::string abilityMessage;
		if (healing->use(enemy, allGameRobots, movementSystem, enemy.getPosition(), abilityMessage) == true) {
			gameNotificationText = enemy.getName() + ": " + abilityMessage;
			gameEventLogger.log(LogLevel::GameInfo, gameNotificationText);
			return;
		}
	}

	RobotAbility* teleport = enemy.getAbility(AbilityType::Teleportation);
	if (teleport != nullptr) {
		Position enemyPosition = enemy.getPosition();
		Position targetPosition = target->getPosition();
		int distance = std::abs(enemyPosition.x - targetPosition.x) +
			std::abs(enemyPosition.y - targetPosition.y);
		if (distance > 3 && distance <= gameConfig.getTeleportRange() + 1) {
			const Position nearTarget[4] = {
				{targetPosition.x - 1, targetPosition.y}, {targetPosition.x + 1, targetPosition.y},
				{targetPosition.x, targetPosition.y - 1}, {targetPosition.x, targetPosition.y + 1}
			};
			Position teleportPosition;
			teleportPosition.x = -1;
			teleportPosition.y = -1;
			for (int i = 0; i < 4; i++) {
				Position candidate = nearTarget[i];
				int teleportDistance = std::abs(enemyPosition.x - candidate.x) +
					std::abs(enemyPosition.y - candidate.y);
				if (teleportDistance <= gameConfig.getTeleportRange() &&
					movementSystem.isPositionAvailable(candidate) == true) {
					teleportPosition = candidate;
					break;
				}
			}
			if (teleportPosition.x >= 0) {
				std::string abilityMessage;
				if (teleport->use(enemy, allGameRobots, movementSystem,
					teleportPosition, abilityMessage) == true) {
					gameNotificationText = enemy.getName() + ": " + abilityMessage;
					gameEventLogger.log(LogLevel::GameInfo, gameNotificationText);
					return;
				}
			}
		}
	}

	Position step = movementSystem.findNextStepToward(enemy, target->getPosition());

	if (step.x == 0 && step.y == 0) {
		std::vector<Position> directions = enemyAI.getDirectionsToTry(
			enemy.getPosition(), target->getPosition());
		for (std::size_t i = 0; i < directions.size(); i++) {
			Position direction = directions[i];
			Position oldPosition = enemy.getPosition();
			MovementSystem::Result result = movementSystem.moveRobot(enemy, direction);
			if (result.moved == true) {
				Position newPosition = enemy.getPosition();
				gameEventLogger.log(LogLevel::GameInfo, enemy.getName() + " переместился из (" +
					std::to_string(oldPosition.x) + ", " + std::to_string(oldPosition.y) + ") в (" +
					std::to_string(newPosition.x) + ", " + std::to_string(newPosition.y) + ").");
			}
			if (result.interacted == true) {
				gameNotificationText = result.message;
				gameEventLogger.log(LogLevel::GameInfo, result.message);
			}
			if (result.moved == true || result.interacted == true) {
				return;
			}
		}
		return;
	}

	Position oldPosition = enemy.getPosition();
	MovementSystem::Result result = movementSystem.moveRobot(enemy, step, 1);
	if (result.moved == true) {
		Position newPosition = enemy.getPosition();
		gameEventLogger.log(LogLevel::GameInfo, enemy.getName() + " переместился из (" +
			std::to_string(oldPosition.x) + ", " + std::to_string(oldPosition.y) + ") в (" +
			std::to_string(newPosition.x) + ", " + std::to_string(newPosition.y) + ").");
	}
	if (result.interacted == true) {
		gameNotificationText = result.message;
		gameEventLogger.log(LogLevel::GameInfo, result.message);
	}
}

void Game::performAllyTurn(Robot& ally) {
	Position allyPosition = ally.getPosition();
	Position playerPosition = mainPlayerPointer->getPosition();

	Robot* nearestEnemy = nullptr;
	int nearestEnemyDistance = std::numeric_limits<int>::max();
	for (std::size_t i = 0; i < allGameRobots.size(); i++) {
		Robot* robot = allGameRobots[i].get();
		if (robot->isAlive() == false || robot->getFaction() != Robot::Faction::Enemy) {
			continue;
		}
		int distance = std::abs(robot->getPosition().x - allyPosition.x) + std::abs(robot->getPosition().y - allyPosition.y);
		if (distance < nearestEnemyDistance) {
			nearestEnemyDistance = distance;
			nearestEnemy = robot;
		}
	}

	Position target;
	bool hasTarget = false;

	if (nearestEnemy != nullptr && nearestEnemyDistance <= 3) {
		target = nearestEnemy->getPosition();
		hasTarget = true;
	} else if (mainPlayerPointer->getHealth() < mainPlayerPointer->getMaxHealth()) {
		target = playerPosition;
		hasTarget = true;
	} else if (nearestEnemy != nullptr) {
		target = nearestEnemy->getPosition();
		hasTarget = true;
	}

	std::vector<Position> directions = hasTarget
		? enemyAI.getDirectionsToTry(allyPosition, target)
		: enemyAI.getRandomDirections();

	for (std::size_t i = 0; i < directions.size(); i++) {
		Position direction = directions[i];
		Position oldPosition = ally.getPosition();
		MovementSystem::Result result = movementSystem.moveRobot(ally, direction);
		if (result.moved == true) {
			Position newPosition = ally.getPosition();
			gameEventLogger.log(LogLevel::GameInfo, ally.getName() + " переместился из (" +
				std::to_string(oldPosition.x) + ", " + std::to_string(oldPosition.y) + ") в (" +
				std::to_string(newPosition.x) + ", " + std::to_string(newPosition.y) + ").");
		}
		if (result.interacted == true) {
			gameNotificationText = result.message;
			gameEventLogger.log(LogLevel::GameInfo, result.message);
		}
		if (result.moved == true || result.interacted == true) {
			return;
		}
	}
}

void Game::finishTurn() {
	if (difficultyModifierSystem.applyRandomStatus(
		*mainPlayerPointer, gameConfig, abilityRandomGenerator) == true) {
		gameNotificationText = "Сработал случайный модификатор сложности: на игрока наложен статус.";
		gameEventLogger.log(LogLevel::GameInfo, gameNotificationText);
	}
	for (std::size_t i = 0; i < allGameRobots.size(); i++) {
		allGameRobots[i]->processTurnStatuses();
		allGameRobots[i]->processTemporaryEffects();
		allGameRobots[i]->restoreEnergy(gameConfig.getEnergyRecovery());
	}
	currentTurnCounter = currentTurnCounter + 1;
	difficultyModifierSystem.resetTurn();

	if (mainPlayerPointer->isAlive() == false) {
		currentGameState = State::Lost;
		gameNotificationText = "Твой робот уничтожен действием статуса.";
		gameEventLogger.log(LogLevel::GameError, gameNotificationText);
		return;
	}

	if (botSpawningFactory.advanceTurn() == true) {
		spawnEnemyFromFactory();
	}
	spawnAllyIfNeeded();

	if (allEnemiesDefeated() == true) {
		currentGameState = State::Won;
		gameNotificationText = "Победа! Все вражеские роботы уничтожены.";
	}
}

void Game::spawnEnemyFromFactory() {
	std::vector<Position> spawnPoints = botSpawningFactory.getAdjacentPositions();
	for (std::size_t i = 0; i < spawnPoints.size(); i++) {
		Position position = spawnPoints[i];
		if (movementSystem.isPositionAvailable(position) == true) {
			std::string name = "Factory-Enemy-" + std::to_string(totalEnemiesCount + 1);
			addEnemy(name, position,
				gameConfig.getEnemyHealth() + mainPlayerPointer->getRank() * gameConfig.getEnemyRankHealthIncrease(),
				gameConfig.getEnemyAttack() + mainPlayerPointer->getRank() * gameConfig.getEnemyRankAttackIncrease());
			botSpawningFactory.markSpawned();
			gameNotificationText = "Завод произвёл нового врага: " + name + ".";
			gameEventLogger.log(LogLevel::GameInfo, gameNotificationText);
			return;
		}
	}
	gameNotificationText = "Завод готов произвести врага, но рядом нет свободной клетки.";
	gameEventLogger.log(LogLevel::GameError, gameNotificationText);
}

bool Game::allEnemiesDefeated() const {
	if (botSpawningFactory.isExhausted() == false) {
		return false;
	}
	for (std::size_t i = 0; i < allGameRobots.size(); i++) {
		if (allGameRobots[i]->getFaction() == Robot::Faction::Enemy && allGameRobots[i]->isAlive() == true) {
			return false;
		}
	}
	return true;
}

void Game::addAbilityToRobot(Robot& robot, AbilityType abilityType) {
	if (abilityType == AbilityType::AreaAttack) {
		robot.addAbility(std::make_unique<AreaAttackAbility>(gameConfig.getAreaAttackEnergy(), gameConfig.getAreaAttackRadius(), gameConfig.getAreaRadiusUpgrade()));
	} else if (abilityType == AbilityType::RangedAttack) {
		robot.addAbility(std::make_unique<RangedAttackAbility>(gameConfig.getRangedAttackEnergy(),
			gameConfig.getRangedAttackDamage(), gameConfig.getRangedAttackRange(),
			gameConfig.getBurningTurns(), gameConfig.getBurningDamage(), gameConfig.getRangedDamageUpgrade()));
	} else if (abilityType == AbilityType::Healing) {
		robot.addAbility(std::make_unique<HealingAbility>(gameConfig.getHealingEnergy(), gameConfig.getHealingAmount(), gameConfig.getHealingUpgrade()));
	} else if (abilityType == AbilityType::Teleportation) {
		robot.addAbility(std::make_unique<TeleportationAbility>(gameConfig.getTeleportEnergy(), gameConfig.getTeleportRange(), gameConfig.getTeleportEnergyDecrease()));
	}
}

void Game::setStartingAbility(AbilityType abilityType) {
	if (mainPlayerPointer == nullptr) {
		return;
	}
	addAbilityToRobot(*mainPlayerPointer, abilityType);
	gameNotificationText = "Получена начальная способность: " + mainPlayerPointer->getAbilities().back()->getName() + ".";
}

bool Game::usePlayerAbility(AbilityType abilityType, Position target) {
	if (difficultyModifierSystem.canUseAbility() == false) {
		gameNotificationText = "На этой сложности можно использовать только одну способность за ход.";
		gameEventLogger.log(LogLevel::GameError, gameNotificationText);
		return false;
	}
	if (currentGameState != State::Playing) {
		return false;
	}
	RobotAbility* ability = mainPlayerPointer->getAbility(abilityType);
	if (ability == nullptr) {
		gameNotificationText = "У тебя нет такой способности.";
		gameEventLogger.log(LogLevel::GameError, gameNotificationText);
		return false;
	}
	int oldRank = mainPlayerPointer->getRank();
	std::string message;
	bool used = ability->use(*mainPlayerPointer, allGameRobots, movementSystem, target, message);
	pendingRankRewards = pendingRankRewards + (mainPlayerPointer->getRank() - oldRank);
	if (used == true) {
		difficultyModifierSystem.markAbilityUsed();
	}
	gameNotificationText = message;
	if (used == true) {
		gameEventLogger.log(LogLevel::GameInfo, mainPlayerPointer->getName() + " использовал способность " + ability->getName() + ". " + message);
	} else {
		gameEventLogger.log(LogLevel::GameError, message);
	}
	return used;
}

bool Game::usePlayerItem(ItemType item) {
	bool used = mainPlayerPointer->useItem(item,
		gameConfig.getHealthItemAmount(), gameConfig.getEnergyItemAmount(),
		gameConfig.getAttackBoostAmount(), gameConfig.getAttackBoostTurns());
	if (used == true) {
		gameNotificationText = "Предмет использован.";
		gameEventLogger.log(LogLevel::GameInfo, mainPlayerPointer->getName() + " использовал предмет.");
	} else {
		gameNotificationText = "Не удалось использовать предмет: проверь здоровье, энергию и инвентарь.";
		gameEventLogger.log(LogLevel::GameError, gameNotificationText);
	}
	return used;
}

bool Game::applyRankReward(const AbilityReward& reward) {
	if (pendingRankRewards <= 0) {
		return false;
	}
	if (difficultyModifierSystem.canUpgradeAbilities() == false && reward.valid == false) {
		pendingRankRewards = pendingRankRewards - 1;
		gameNotificationText = "Новые способности закончились. Улучшения на этой сложности запрещены.";
		return true;
	}
	if (difficultyModifierSystem.canUpgradeAbilities() == false && reward.addNewAbility == false) {
		gameNotificationText = "На этой сложности улучшать способности нельзя.";
		return false;
	}
	if (reward.valid == false) {
		return false;
	}
	if (reward.addNewAbility == true) {
		if (mainPlayerPointer->hasAbility(reward.abilityType) == true) {
			return false;
		}
		addAbilityToRobot(*mainPlayerPointer, reward.abilityType);
		gameNotificationText = "Получена новая способность.";
	} else {
		RobotAbility* ability = mainPlayerPointer->getAbility(reward.abilityType);
		if (ability == nullptr) {
			return false;
		}
		ability->upgrade();
		gameNotificationText = "Способность улучшена.";
	}
	pendingRankRewards = pendingRankRewards - 1;
	gameEventLogger.log(LogLevel::GameInfo, "Ранг игрока повышен до " + std::to_string(mainPlayerPointer->getRank()) + ".");
	return true;
}

void Game::setLogger(LoggerBase* logger) {
	gameEventLogger.setLogger(logger);
}

void Game::copyPlayerProgressFrom(const Game& source, bool preserveStatuses) {
	mainPlayerPointer->copyProgressFrom(source.getPlayer(), preserveStatuses);
}

void Game::setDifficultyModifiers(const std::array<bool, 4>& modifiers) {
	difficultyModifierSystem.setModifiers(modifiers);
}

void Game::setDifficultySettings(int difficultyLevel, const std::array<bool, 4>& modifiers) {
	difficultyModifierSystem.setSettings(difficultyLevel, modifiers);
}

int Game::getDifficultyLevel() const {
	return difficultyModifierSystem.getDifficultyLevel();
}

const std::array<bool, 4>& Game::getDifficultyModifiers() const {
	return difficultyModifierSystem.getModifiers();
}

bool Game::canUpgradeAbilities() const {
	return difficultyModifierSystem.canUpgradeAbilities();
}

bool Game::shouldPreserveStatusesBetweenLevels() const {
	return difficultyModifierSystem.shouldPreserveStatuses();
}

int Game::getPendingRankRewards() const {
	return pendingRankRewards;
}

void Game::refreshVisibility() {
	visibilitySystem.update(*mainPlayerPointer);
}

const GameField& Game::getField() const {
	return currentGameField;
}

const std::vector<std::unique_ptr<Robot>>& Game::getRobots() const {
	return allGameRobots;
}

const Robot& Game::getPlayer() const {
	return *mainPlayerPointer;
}

const Factory& Game::getFactory() const {
	return botSpawningFactory;
}

bool Game::isVisible(Position position) const {
	bool result = visibilitySystem.isVisible(position, *mainPlayerPointer);
	return result;
}

bool Game::isRememberedSpecial(Position position) const {
	bool result = visibilitySystem.isRememberedSpecial(position);
	return result;
}

bool Game::isRememberedStatusCell(Position position) const {
	bool result = visibilitySystem.isRememberedStatusCell(position);
	return result;
}

std::vector<std::string> Game::getRememberedStatusNames(Position position) const {
	return visibilitySystem.getRememberedStatusNames(position);
}

bool Game::isFactoryDiscovered() const {
	bool result = visibilitySystem.isFactoryDiscovered();
	return result;
}

int Game::getTurnNumber() const {
	return currentTurnCounter;
}

const std::string& Game::getLastMessage() const {
	return gameNotificationText;
}

Game::State Game::getState() const {
	return currentGameState;
}