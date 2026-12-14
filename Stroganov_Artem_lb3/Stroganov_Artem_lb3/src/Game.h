#ifndef GAME_H
#define GAME_H

#include <array>
#include <memory>
#include <random>
#include <string>
#include <vector>
#include "AbilityType.h"
#include "EnemyAI.h"
#include "Factory.h"
#include "GameCommand.h"
#include "DifficultyModifierSystem.h"
#include "GameEventLogger.h"
#include "GameConfig.h"
#include "GameField.h"
#include "ItemType.h"
#include "MovementSystem.h"
#include "Robot.h"
#include "VisibilitySystem.h"

class LoggerBase;

class Game {
	friend class SaveSystem;
public:
	enum class State {
		Playing,
		Won,
		Lost,
		Quit,
		Menu
	};
	Game(int width = 16, int height = 12, int factorySpawnInterval = 5);
	explicit Game(const GameConfig& config);
	Game(const GameConfig& config, const std::vector<std::string>& fixedLayout);
	void copyPlayerProgressFrom(const Game& source, bool preserveStatuses);
	void setLogger(LoggerBase* logger);
	void setDifficultyModifiers(const std::array<bool, 4>& modifiers);
	void setDifficultySettings(int difficultyLevel, const std::array<bool, 4>& modifiers);
	int getDifficultyLevel() const;
	const std::array<bool, 4>& getDifficultyModifiers() const;
	bool canUpgradeAbilities() const;
	bool shouldPreserveStatusesBetweenLevels() const;
	void refreshVisibility();
	void processCommand(GameCommand command);
	void setStartingAbility(AbilityType abilityType);
	bool usePlayerAbility(AbilityType abilityType, Position target);
	bool usePlayerItem(ItemType item);
	bool applyRankReward(const AbilityReward& reward);
	int getPendingRankRewards() const;
	const GameField& getField() const;
	const std::vector<std::unique_ptr<Robot>>& getRobots() const;
	const Robot& getPlayer() const;
	const Factory& getFactory() const;
	bool isVisible(Position position) const;
	bool isRememberedSpecial(Position position) const;
	bool isRememberedStatusCell(Position position) const;
	std::vector<std::string> getRememberedStatusNames(Position position) const;
	bool isFactoryDiscovered() const;
	int getTurnNumber() const;
	const std::string& getLastMessage() const;
	State getState() const;
private:
	GameConfig gameConfig;
	GameField currentGameField;
	Factory botSpawningFactory;
	std::vector<std::unique_ptr<Robot>> allGameRobots;
	VisibilitySystem visibilitySystem;
	MovementSystem movementSystem;
	EnemyAI enemyAI;
	Robot* mainPlayerPointer;
	int currentTurnCounter;
	int totalEnemiesCount;
	int totalAlliesCount;
	int turnsSinceAllySpawn;
	int pendingRankRewards;
	State currentGameState;
	std::string gameNotificationText;
	std::mt19937 abilityRandomGenerator;
	DifficultyModifierSystem difficultyModifierSystem;
	bool isFixedLayout;
	GameEventLogger gameEventLogger;
	void prepareStartPositions();
	void addEnemy(const std::string& name, Position position, int health, int attack);
	void addAlly(const std::string& name, Position position);
	void spawnAllyIfNeeded();
	int countLivingAllies() const;
	void performPlayerCommand(GameCommand command);
	void performComputerTurns();
	void performEnemyTurn(Robot& enemy);
	void performAllyTurn(Robot& ally);
	void finishTurn();
	void spawnEnemyFromFactory();
	bool allEnemiesDefeated() const;
	void addAbilityToRobot(Robot& robot, AbilityType abilityType);
};

#endif