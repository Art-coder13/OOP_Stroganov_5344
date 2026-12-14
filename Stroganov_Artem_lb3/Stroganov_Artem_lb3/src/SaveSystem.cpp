#include "SaveSystem.h"

#include <array>
#include <fstream>
#include <iomanip>
#include <sstream>

#include "AreaAttackAbility.h"
#include "BurningStatus.h"
#include "Cell.h"
#include "EnemyAI.h"
#include "Factory.h"
#include "Game.h"
#include "GameField.h"
#include "HealingAbility.h"
#include "Inventory.h"
#include "ItemPickupStatus.h"
#include "OverloadStatus.h"
#include "RangedAttackAbility.h"
#include "Robot.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"
#include "TeleportationAbility.h"

bool SaveSystem::save(const Game& game, const std::string& fileName,
	std::size_t levelNumber, const std::string& campaignMode, std::string& errorMessage) const {
	if (game.currentGameState != Game::State::Playing) {
		errorMessage = "Сохранение доступно только во время активной игры.";
		return false;
	}

	if (campaignMode != "Fixed" && campaignMode != "Random" && campaignMode != "Infinite") {
		errorMessage = "Неизвестный режим кампании. Сохранение отменено.";
		return false;
	}

	std::ofstream outputFile(fileName);
	if (outputFile.is_open() == false) {
		errorMessage = "Не удалось создать файл сохранения " + fileName + ".";
		return false;
	}

	outputFile << "ROBOT_GAME_SAVE 5\n" << levelNumber << ' '
		<< std::quoted(campaignMode) << '\n';
	writeConfig(outputFile, game.gameConfig);
	outputFile << game.currentTurnCounter << ' ' << game.totalEnemiesCount << ' '
		<< game.totalAlliesCount << ' ' << game.turnsSinceAllySpawn << ' '
		<< game.pendingRankRewards << ' ' << static_cast<int>(game.currentGameState) << ' '
		<< game.difficultyModifierSystem.hasUsedAbilityThisTurn() << ' ' << game.isFixedLayout << ' '
		<< game.difficultyModifierSystem.getDifficultyLevel() << ' '
		<< std::quoted(game.gameNotificationText) << '\n';
	const std::array<bool, 4>& savedModifiers = game.difficultyModifierSystem.getModifiers();
	for (std::size_t i = 0; i < savedModifiers.size(); i++) {
		outputFile << savedModifiers[i] << ' ';
	}
	outputFile << '\n';

	outputFile << game.botSpawningFactory.factoryCorner.x << ' '
		<< game.botSpawningFactory.factoryCorner.y << ' '
		<< game.botSpawningFactory.cooldownTurns << ' '
		<< game.botSpawningFactory.turnsPassed << ' '
		<< game.botSpawningFactory.spawnedCount << ' '
		<< game.botSpawningFactory.maxSpawns << '\n';

	std::ostringstream fieldRandomState;
	fieldRandomState << game.currentGameField.pseudoRandomGenerator;
	std::ostringstream abilityRandomState;
	abilityRandomState << game.abilityRandomGenerator;
	std::ostringstream enemyRandomState;
	enemyRandomState << game.enemyAI.randomGenerator;
	outputFile << std::quoted(fieldRandomState.str()) << '\n'
		<< std::quoted(abilityRandomState.str()) << '\n'
		<< std::quoted(enemyRandomState.str()) << '\n';

	int fieldWidth = game.currentGameField.fieldTotalWidth;
	int fieldHeight = game.currentGameField.fieldTotalHeight;
	outputFile << fieldWidth << ' ' << fieldHeight << '\n';
	for (int y = 0; y < fieldHeight; y++) {
		for (int x = 0; x < fieldWidth; x++) {
			const Cell& cell = game.currentGameField.mapCellsGrid[y][x];
			outputFile << cell.isThisCellPassable << ' ' << cell.cellMovementCost << ' '
				<< cell.cellStatuses.size() << '\n';
			for (std::size_t i = 0; i < cell.cellStatuses.size(); i++) {
				writeStatus(outputFile, *cell.cellStatuses[i]);
			}
		}
	}

	std::size_t playerIndex = 0;
	for (std::size_t i = 0; i < game.allGameRobots.size(); i++) {
		if (game.allGameRobots[i].get() == game.mainPlayerPointer) {
			playerIndex = i;
			break;
		}
	}
	outputFile << game.allGameRobots.size() << ' ' << playerIndex << '\n';
	for (std::size_t i = 0; i < game.allGameRobots.size(); i++) {
		writeRobot(outputFile, *game.allGameRobots[i]);
	}

	outputFile << game.visibilitySystem.factoryDiscovered << '\n';
	for (int y = 0; y < fieldHeight; y++) {
		for (int x = 0; x < fieldWidth; x++) {
			outputFile << game.visibilitySystem.rememberedSpecialCells[y][x] << ' '
				<< game.visibilitySystem.rememberedStatusCells[y][x] << ' '
				<< game.visibilitySystem.rememberedStatusNames[y][x].size() << '\n';
			for (std::size_t i = 0; i < game.visibilitySystem.rememberedStatusNames[y][x].size(); i++) {
				outputFile << std::quoted(game.visibilitySystem.rememberedStatusNames[y][x][i]) << '\n';
			}
		}
	}

	if (outputFile.good() == false) {
		errorMessage = "Не удалось полностью записать файл сохранения.";
		return false;
	}
	errorMessage.clear();
	return true;
}

bool SaveSystem::getCampaignMode(const std::string& fileName, std::string& campaignMode,
	std::string& errorMessage) const {
	std::ifstream inputFile(fileName);
	if (inputFile.is_open() == false) {
		errorMessage = "Файл сохранения " + fileName + " не найден или недоступен.";
		return false;
	}

	std::string signature;
	int version = 0;
	std::size_t levelNumber = 0;
	std::string loadedCampaignMode;
	if (!(inputFile >> signature >> version) || signature != "ROBOT_GAME_SAVE" || version != 5 ||
		!(inputFile >> levelNumber >> std::quoted(loadedCampaignMode)) ||
		levelNumber < 1 || levelNumber > 1000000 ||
		(loadedCampaignMode != "Fixed" && loadedCampaignMode != "Random" &&
			loadedCampaignMode != "Infinite")) {
		errorMessage = "Файл сохранения имеет неизвестный формат или содержит некорректный режим игры.";
		return false;
	}

	campaignMode = loadedCampaignMode;
	errorMessage.clear();
	return true;
}

bool SaveSystem::load(Game& game, const std::string& fileName,
	std::size_t& levelNumber, const std::string& expectedCampaignMode, std::string& errorMessage) const {
	std::ifstream inputFile(fileName);
	if (inputFile.is_open() == false) {
		errorMessage = "Файл сохранения " + fileName + " не найден или недоступен.";
		return false;
	}

	std::string signature;
	int version = 0;
	if (!(inputFile >> signature >> version) || signature != "ROBOT_GAME_SAVE" || version != 5) {
		errorMessage = "Файл сохранения имеет неизвестный формат или версию. Требуется сохранение версии 5.";
		return false;
	}

	std::size_t loadedLevelNumber = 0;
	std::string loadedCampaignMode;
	GameConfig loadedConfig;

	if (!(inputFile >> loadedLevelNumber >> std::quoted(loadedCampaignMode)) ||
		loadedLevelNumber < 1 || loadedLevelNumber > 1000000 ||
		(loadedCampaignMode != "Fixed" && loadedCampaignMode != "Random" &&
			loadedCampaignMode != "Infinite")) {
		errorMessage = "Файл сохранения содержит некорректные данные о режиме кампании.";
		return false;
	}

	if (loadedCampaignMode != expectedCampaignMode) {
		errorMessage = "Сохранение создано в другом режиме игры. Во время игры можно загрузить сохранение только текущего режима.";
		return false;
	}

	if (readConfig(inputFile, loadedConfig) == false) {
		errorMessage = "Файл сохранения содержит некорректные настройки игры.";
		return false;
	}

	Game candidate(loadedConfig);
	if (readCandidate(inputFile, candidate) == false) {
		errorMessage = "Файл сохранения повреждён или содержит недопустимые значения. Текущая игра не изменена.";
		return false;
	}

	copyCandidate(game, candidate);
	levelNumber = loadedLevelNumber;
	errorMessage.clear();
	return true;
}

void SaveSystem::writeConfig(std::ostream& outputFile, const GameConfig& config) const {
	outputFile << config.getMapWidth() << ' ' << config.getMapHeight() << ' '
		<< config.getFactorySpawnInterval() << ' ' << config.getFactoryMaxSpawns() << ' '
		<< config.getEnergyRecovery() << ' ' << config.getMaxActiveAllies() << ' ' << config.getAllySpawnInterval() << ' '
		<< config.getPlayerHealth() << ' ' << config.getPlayerAttack() << ' ' << config.getPlayerEnergy() << ' '
		<< config.getPlayerSpeed() << ' ' << config.getPlayerVisibility() << ' '
		<< config.getEnemyHealth() << ' ' << config.getEnemyAttack() << ' ' << config.getEnemyEnergy() << ' '
		<< config.getEnemySpeed() << ' ' << config.getEnemyVisibility() << ' ' << config.getEnemyInitialRank() << ' '
		<< config.getAllyHealth() << ' ' << config.getAllyAttack() << ' ' << config.getAllyEnergy() << ' '
		<< config.getAllySpeed() << ' ' << config.getAllyVisibility() << ' '
		<< config.getAreaAttackEnergy() << ' ' << config.getRangedAttackEnergy() << ' '
		<< config.getRangedAttackDamage() << ' ' << config.getHealingEnergy() << ' '
		<< config.getHealingAmount() << ' ' << config.getTeleportEnergy() << ' '
		<< config.getAreaAttackRadius() << ' ' << config.getRangedAttackRange() << ' ' << config.getTeleportRange() << ' '
		<< config.getEnemyRankHealthIncrease() << ' ' << config.getEnemyRankAttackIncrease() << ' '
		<< config.getAreaRadiusUpgrade() << ' ' << config.getRangedDamageUpgrade() << ' '
		<< config.getHealingUpgrade() << ' ' << config.getTeleportEnergyDecrease() << ' '
		<< config.getEnemyRandomMoveDistance() << ' ' << config.getEnemyRandomMoveChance() << ' '
		<< config.getSlowTurns() << ' ' << config.getBurningTurns() << ' ' << config.getBurningDamage() << ' '
		<< config.getShieldMin() << ' ' << config.getShieldMax() << ' '
		<< config.getCellOneStatusChance() << ' ' << config.getCellTwoStatusChance() << ' '
		<< config.getItemStatusChance() << ' ' << config.getWallTerrainChance() << ' '
		<< config.getSlowTerrainChance() << ' ' << config.getSlowCostMin() << ' ' << config.getSlowCostMax() << ' '
		<< config.getFriendlyHealAmount() << ' ' << config.getInitialExperienceForRank() << ' '
		<< config.getExperiencePerEnemy() << ' ' << config.getRankHealthIncrease() << ' '
		<< config.getRankAttackIncrease() << ' ' << config.getRankEnergyIncrease() << ' '
		<< config.getRankExperienceIncrease() << ' ' << config.getSpeedRankInterval() << ' '
		<< config.getHealthItemAmount() << ' ' << config.getEnergyItemAmount() << ' '
		<< config.getAttackBoostAmount() << ' ' << config.getAttackBoostTurns() << '\n';
}

bool SaveSystem::readConfig(std::istream& inputFile, GameConfig& config) const {
	GameConfig loadedConfig;
	std::vector<int*> values = {
		&loadedConfig.mapWidth, &loadedConfig.mapHeight, &loadedConfig.factorySpawnInterval, &loadedConfig.factoryMaxSpawns,
		&loadedConfig.energyRecovery, &loadedConfig.maxActiveAllies, &loadedConfig.allySpawnInterval,
		&loadedConfig.playerHealth, &loadedConfig.playerAttack, &loadedConfig.playerEnergy, &loadedConfig.playerSpeed,
		&loadedConfig.playerVisibility, &loadedConfig.enemyHealth, &loadedConfig.enemyAttack, &loadedConfig.enemyEnergy,
		&loadedConfig.enemySpeed, &loadedConfig.enemyVisibility, &loadedConfig.enemyInitialRank, &loadedConfig.allyHealth, &loadedConfig.allyAttack,
		&loadedConfig.allyEnergy, &loadedConfig.allySpeed, &loadedConfig.allyVisibility, &loadedConfig.areaAttackEnergy,
		&loadedConfig.rangedAttackEnergy, &loadedConfig.rangedAttackDamage, &loadedConfig.healingEnergy,
		&loadedConfig.healingAmount, &loadedConfig.teleportEnergy, &loadedConfig.areaAttackRadius,
		&loadedConfig.rangedAttackRange, &loadedConfig.teleportRange, &loadedConfig.enemyRankHealthIncrease,
		&loadedConfig.enemyRankAttackIncrease, &loadedConfig.areaRadiusUpgrade, &loadedConfig.rangedDamageUpgrade,
		&loadedConfig.healingUpgrade, &loadedConfig.teleportEnergyDecrease, &loadedConfig.enemyRandomMoveDistance,
		&loadedConfig.enemyRandomMoveChance, &loadedConfig.slowTurns, &loadedConfig.burningTurns, &loadedConfig.burningDamage,
		&loadedConfig.shieldMin, &loadedConfig.shieldMax, &loadedConfig.cellOneStatusChance, &loadedConfig.cellTwoStatusChance,
		&loadedConfig.itemStatusChance, &loadedConfig.wallTerrainChance, &loadedConfig.slowTerrainChance,
		&loadedConfig.slowCostMin, &loadedConfig.slowCostMax, &loadedConfig.friendlyHealAmount,
		&loadedConfig.initialExperienceForRank, &loadedConfig.experiencePerEnemy, &loadedConfig.rankHealthIncrease,
		&loadedConfig.rankAttackIncrease, &loadedConfig.rankEnergyIncrease, &loadedConfig.rankExperienceIncrease,
		&loadedConfig.speedRankInterval, &loadedConfig.healthItemAmount, &loadedConfig.energyItemAmount,
		&loadedConfig.attackBoostAmount, &loadedConfig.attackBoostTurns
	};
	for (std::size_t i = 0; i < values.size(); i++) {
		if (!(inputFile >> *values[i])) {
			return false;
		}
	}
	if (loadedConfig.checkValues() == false) {
		return false;
	}
	config = loadedConfig;
	return true;
}

void SaveSystem::writeStatus(std::ostream& outputFile, const RobotStatus& status) const {
	outputFile << static_cast<int>(status.getType()) << ' ';
	if (status.getType() == StatusType::Slow) {
		const SlowStatus& slow = dynamic_cast<const SlowStatus&>(status);
		outputFile << slow.turnsLeft << ' ' << slow.isNew << '\n';
	} else if (status.getType() == StatusType::Burning) {
		const BurningStatus& burning = dynamic_cast<const BurningStatus&>(status);
		outputFile << burning.turnsLeft << ' ' << burning.damagePerTurn << ' ' << burning.isNew << '\n';
	} else if (status.getType() == StatusType::Shield) {
		const ShieldStatus& shield = dynamic_cast<const ShieldStatus&>(status);
		outputFile << shield.shieldPoints << '\n';
	} else if (status.getType() == StatusType::ItemPickup) {
		const ItemPickupStatus& pickup = dynamic_cast<const ItemPickupStatus&>(status);
		outputFile << static_cast<int>(pickup.itemType) << '\n';
	} else {
		outputFile << '\n';
	}
}

std::unique_ptr<RobotStatus> SaveSystem::readStatus(std::istream& inputFile, bool& valid) const {
	int type = -1;
	if (!(inputFile >> type) || type < static_cast<int>(StatusType::Slow) ||
		type > static_cast<int>(StatusType::ItemPickup)) {
		valid = false;
		return nullptr;
	}
	if (type == static_cast<int>(StatusType::Slow)) {
		int turns = 0;
		bool isNew = false;
		if (!(inputFile >> turns >> isNew) || turns < 1) {
			valid = false;
			return nullptr;
		}
		std::unique_ptr<SlowStatus> status = std::make_unique<SlowStatus>(turns);
		status->isNew = isNew;
		return status;
	}
	if (type == static_cast<int>(StatusType::Overload)) {
		return std::make_unique<OverloadStatus>();
	}
	if (type == static_cast<int>(StatusType::Burning)) {
		int turns = 0;
		int damage = 0;
		bool isNew = false;
		if (!(inputFile >> turns >> damage >> isNew) || turns < 1 || damage < 1) {
			valid = false;
			return nullptr;
		}
		std::unique_ptr<BurningStatus> status = std::make_unique<BurningStatus>(turns, damage);
		status->isNew = isNew;
		return status;
	}
	if (type == static_cast<int>(StatusType::Shield)) {
		int strength = 0;
		if (!(inputFile >> strength) || strength < 1) {
			valid = false;
			return nullptr;
		}
		return std::make_unique<ShieldStatus>(strength);
	}
	int item = -1;
	if (!(inputFile >> item) || item < 0 || item > 2) {
		valid = false;
		return nullptr;
	}
	return std::make_unique<ItemPickupStatus>(static_cast<ItemType>(item));
}

void SaveSystem::writeAbility(std::ostream& outputFile, const RobotAbility& ability) const {
	outputFile << static_cast<int>(ability.getType()) << ' ';
	if (ability.getType() == AbilityType::AreaAttack) {
		const AreaAttackAbility& value = dynamic_cast<const AreaAttackAbility&>(ability);
		outputFile << value.energyCost << ' ' << value.attackRadius << ' ' << value.radiusIncrease << '\n';
	} else if (ability.getType() == AbilityType::RangedAttack) {
		const RangedAttackAbility& value = dynamic_cast<const RangedAttackAbility&>(ability);
		outputFile << value.energyCost << ' ' << value.damage << ' ' << value.attackRange << ' '
			<< value.burningTurns << ' ' << value.burningDamage << ' ' << value.damageUpgrade << '\n';
	} else if (ability.getType() == AbilityType::Healing) {
		const HealingAbility& value = dynamic_cast<const HealingAbility&>(ability);
		outputFile << value.energyCost << ' ' << value.healingAmount << ' ' << value.healingIncrease << '\n';
	} else {
		const TeleportationAbility& value = dynamic_cast<const TeleportationAbility&>(ability);
		outputFile << value.energyCost << ' ' << value.teleportRange << ' ' << value.energyDecrease << '\n';
	}
}

std::unique_ptr<RobotAbility> SaveSystem::readAbility(std::istream& inputFile, bool& valid) const {
	int type = -1;
	if (!(inputFile >> type) || type < 0 || type > 3) {
		valid = false;
		return nullptr;
	}
	if (type == static_cast<int>(AbilityType::AreaAttack)) {
		int cost = 0;
		int radius = 0;
		int increase = 0;
		if (!(inputFile >> cost >> radius >> increase) || cost < 1 || radius < 1 || increase < 1) {
			valid = false;
			return nullptr;
		}
		return std::make_unique<AreaAttackAbility>(cost, radius, increase);
	}
	if (type == static_cast<int>(AbilityType::RangedAttack)) {
		int cost = 0;
		int damage = 0;
		int range = 0;
		int burningTurns = 0;
		int burningDamage = 0;
		int damageUpgrade = 0;
		if (!(inputFile >> cost >> damage >> range >> burningTurns >> burningDamage >> damageUpgrade) ||
			cost < 1 || damage < 1 || range < 1 || burningTurns < 1 || burningDamage < 1 || damageUpgrade < 1) {
			valid = false;
			return nullptr;
		}
		return std::make_unique<RangedAttackAbility>(cost, damage, range, burningTurns, burningDamage, damageUpgrade);
	}
	if (type == static_cast<int>(AbilityType::Healing)) {
		int cost = 0;
		int amount = 0;
		int increase = 0;
		if (!(inputFile >> cost >> amount >> increase) || cost < 1 || amount < 1 || increase < 1) {
			valid = false;
			return nullptr;
		}
		return std::make_unique<HealingAbility>(cost, amount, increase);
	}
	int cost = 0;
	int range = 0;
	int decrease = 0;
	if (!(inputFile >> cost >> range >> decrease) || cost < 1 || range < 1 || decrease < 1) {
		valid = false;
		return nullptr;
	}
	return std::make_unique<TeleportationAbility>(cost, range, decrease);
}

void SaveSystem::writeRobot(std::ostream& outputFile, const Robot& robot) const {
	outputFile << std::quoted(robot.botNameString) << ' '
		<< static_cast<int>(robot.botFactionGroup) << ' '
		<< robot.botCurrentPos.x << ' ' << robot.botCurrentPos.y << ' '
		<< robot.botHpPoints << ' ' << robot.botMaxHpPoints << ' ' << robot.botAttackPower << ' '
		<< robot.botEnergyPoints << ' ' << robot.botMaxEnergyPoints << ' '
		<< robot.botExp << ' ' << robot.botExpLimitForRank << ' ' << robot.botRankLevel << ' '
		<< robot.botSpeedValue << ' ' << robot.botViewRange << ' '
		<< robot.temporaryAttackBonus << ' ' << robot.temporaryAttackTurns << ' '
		<< robot.friendlyHealValue << ' ' << robot.experienceReward << ' '
		<< robot.rankHealthIncrease << ' ' << robot.rankAttackIncrease << ' '
		<< robot.rankEnergyIncrease << ' ' << robot.rankExperienceIncrease << ' '
		<< robot.speedRankInterval << '\n';
	outputFile << robot.abilities.size() << '\n';
	for (std::size_t i = 0; i < robot.abilities.size(); i++) {
		writeAbility(outputFile, *robot.abilities[i]);
	}
	outputFile << robot.statuses.size() << '\n';
	for (std::size_t i = 0; i < robot.statuses.size(); i++) {
		writeStatus(outputFile, *robot.statuses[i]);
	}
	outputFile << (robot.inventory != nullptr) << ' ';
	if (robot.inventory != nullptr) {
		outputFile << robot.inventory->getCount(ItemType::HealthKit) << ' '
			<< robot.inventory->getCount(ItemType::EnergyCell) << ' '
			<< robot.inventory->getCount(ItemType::AttackBoost);
	} else {
		outputFile << "0 0 0";
	}
	outputFile << '\n';
}

std::unique_ptr<Robot> SaveSystem::readRobot(std::istream& inputFile, const GameConfig&,
	int fieldWidth, int fieldHeight, bool& valid) const {
	std::string name;
	int faction = -1;
	Position position;
	int health = 0;
	int maxHealth = 0;
	int attack = 0;
	int energy = 0;
	int maxEnergy = 0;
	int experience = 0;
	int experienceLimit = 0;
	int rank = 0;
	int speed = 0;
	int visibility = 0;
	int temporaryAttackBonus = 0;
	int temporaryAttackTurns = 0;
	int friendlyHeal = 0;
	int experienceReward = 0;
	int rankHealthIncrease = 0;
	int rankAttackIncrease = 0;
	int rankEnergyIncrease = 0;
	int rankExperienceIncrease = 0;
	int speedRankInterval = 0;
	if (!(inputFile >> std::quoted(name) >> faction >> position.x >> position.y
		>> health >> maxHealth >> attack >> energy >> maxEnergy
		>> experience >> experienceLimit >> rank >> speed >> visibility
		>> temporaryAttackBonus >> temporaryAttackTurns >> friendlyHeal >> experienceReward
		>> rankHealthIncrease >> rankAttackIncrease >> rankEnergyIncrease
		>> rankExperienceIncrease >> speedRankInterval)) {
		valid = false;
		return nullptr;
	}
	if (name.empty() || faction < 0 || faction > 2 || position.x < 0 || position.x >= fieldWidth ||
		position.y < 0 || position.y >= fieldHeight || health < 0 || maxHealth < 1 || health > maxHealth ||
		attack < 1 || energy < 0 || maxEnergy < 0 || energy > maxEnergy || experience < 0 ||
		experienceLimit < 1 || rank < 1 || speed < 1 || speed > 10 || visibility < 1 || visibility > 12 ||
		temporaryAttackBonus < 0 || temporaryAttackTurns < 0 || friendlyHeal < 1 || experienceReward < 1 ||
		rankHealthIncrease < 1 || rankAttackIncrease < 1 || rankEnergyIncrease < 0 ||
		rankExperienceIncrease < 0 || speedRankInterval < 1) {
		valid = false;
		return nullptr;
	}

	std::unique_ptr<Robot> robot = std::make_unique<Robot>(name,
		static_cast<Robot::Faction>(faction), position, maxHealth, attack, maxEnergy, speed, visibility);
	robot->botHpPoints = health;
	robot->botEnergyPoints = energy;
	robot->botExp = experience;
	robot->botExpLimitForRank = experienceLimit;
	robot->botRankLevel = rank;
	robot->temporaryAttackBonus = temporaryAttackBonus;
	robot->temporaryAttackTurns = temporaryAttackTurns;
	robot->friendlyHealValue = friendlyHeal;
	robot->experienceReward = experienceReward;
	robot->rankHealthIncrease = rankHealthIncrease;
	robot->rankAttackIncrease = rankAttackIncrease;
	robot->rankEnergyIncrease = rankEnergyIncrease;
	robot->rankExperienceIncrease = rankExperienceIncrease;
	robot->speedRankInterval = speedRankInterval;
	robot->isProcessingStatuses = false;

	std::size_t abilityCount = 0;
	if (!(inputFile >> abilityCount) || abilityCount > 4) {
		valid = false;
		return nullptr;
	}
	for (std::size_t i = 0; i < abilityCount; i++) {
		std::unique_ptr<RobotAbility> ability = readAbility(inputFile, valid);
		if (valid == false || ability == nullptr || robot->hasAbility(ability->getType()) == true) {
			valid = false;
			return nullptr;
		}
		robot->abilities.push_back(std::move(ability));
	}

	std::size_t statusCount = 0;
	if (!(inputFile >> statusCount) || statusCount > 20) {
		valid = false;
		return nullptr;
	}
	for (std::size_t i = 0; i < statusCount; i++) {
		std::unique_ptr<RobotStatus> status = readStatus(inputFile, valid);
		if (valid == false || status == nullptr || status->getType() == StatusType::ItemPickup) {
			valid = false;
			return nullptr;
		}
		robot->statuses.push_back(std::move(status));
	}

	bool hasInventory = false;
	int healthItems = 0;
	int energyItems = 0;
	int attackItems = 0;
	if (!(inputFile >> hasInventory >> healthItems >> energyItems >> attackItems) ||
		healthItems < 0 || energyItems < 0 || attackItems < 0 ||
		healthItems > 10000 || energyItems > 10000 || attackItems > 10000 ||
		(hasInventory != (faction == static_cast<int>(Robot::Faction::Player)))) {
		valid = false;
		return nullptr;
	}
	if (hasInventory == true) {
		robot->inventory->items[ItemType::HealthKit] = healthItems;
		robot->inventory->items[ItemType::EnergyCell] = energyItems;
		robot->inventory->items[ItemType::AttackBoost] = attackItems;
	}
	return robot;
}

bool SaveSystem::readCandidate(std::istream& inputFile, Game& candidate) const {
	GameConfig loadedConfig = candidate.gameConfig;
	candidate.currentGameField = GameField(loadedConfig.getMapWidth(), loadedConfig.getMapHeight(),
		loadedConfig.getCellOneStatusChance(), loadedConfig.getCellTwoStatusChance(), loadedConfig.getItemStatusChance(),
		loadedConfig.getSlowTurns(), loadedConfig.getBurningTurns(), loadedConfig.getBurningDamage(),
		loadedConfig.getShieldMin(), loadedConfig.getShieldMax(), loadedConfig.getWallTerrainChance(),
		loadedConfig.getSlowTerrainChance(), loadedConfig.getSlowCostMin(), loadedConfig.getSlowCostMax());
	candidate.botSpawningFactory = Factory(Position{loadedConfig.getMapWidth() / 2 - 1, loadedConfig.getMapHeight() / 2 - 1},
		loadedConfig.getFactorySpawnInterval(), loadedConfig.getFactoryMaxSpawns());

	int currentTurn = 0;
	int totalEnemies = 0;
	int totalAllies = 0;
	int turnsSinceAllySpawn = 0;
	int pendingRankRewards = 0;
	int state = -1;
	bool abilityUsed = false;
	bool fixedLayout = false;
	int difficultyLevel = 2;
	std::string notification;
	if (!(inputFile >> currentTurn >> totalEnemies >> totalAllies >> turnsSinceAllySpawn
		>> pendingRankRewards >> state >> abilityUsed >> fixedLayout >> difficultyLevel >> std::quoted(notification))) {
		return false;
	}
	if (currentTurn < 1 || totalEnemies < 0 || totalAllies < 0 || turnsSinceAllySpawn < 0 ||
		pendingRankRewards < 0 || difficultyLevel < 1 || difficultyLevel > 3 ||
		state != static_cast<int>(Game::State::Playing)) {
		return false;
	}
	candidate.currentTurnCounter = currentTurn;
	candidate.totalEnemiesCount = totalEnemies;
	candidate.totalAlliesCount = totalAllies;
	candidate.turnsSinceAllySpawn = turnsSinceAllySpawn;
	candidate.pendingRankRewards = pendingRankRewards;
	candidate.currentGameState = static_cast<Game::State>(state);
	candidate.difficultyModifierSystem.setAbilityUsedThisTurn(abilityUsed);
	candidate.isFixedLayout = fixedLayout;
	candidate.gameNotificationText = notification;
	std::array<bool, 4> loadedModifiers{false, false, false, false};
	for (std::size_t i = 0; i < loadedModifiers.size(); i++) {
		if (!(inputFile >> loadedModifiers[i])) {
			return false;
		}
	}
	candidate.difficultyModifierSystem.setSettings(difficultyLevel, loadedModifiers);

	int factoryX = 0;
	int factoryY = 0;
	int factoryInterval = 0;
	int factoryTurnsPassed = 0;
	int factorySpawned = 0;
	int factoryMaxSpawns = 0;
	if (!(inputFile >> factoryX >> factoryY >> factoryInterval >> factoryTurnsPassed
		>> factorySpawned >> factoryMaxSpawns)) {
		return false;
	}
	if (factoryX < 0 || factoryY < 0 || factoryX + 1 >= loadedConfig.getMapWidth() ||
		factoryY + 1 >= loadedConfig.getMapHeight() || factoryInterval < 1 ||
		factoryTurnsPassed < 0 || factoryTurnsPassed >= factoryInterval || factorySpawned < 0 ||
		factoryMaxSpawns < 0 || factorySpawned > factoryMaxSpawns) {
		return false;
	}
	candidate.botSpawningFactory.factoryCorner = Position{factoryX, factoryY};
	candidate.botSpawningFactory.cooldownTurns = factoryInterval;
	candidate.botSpawningFactory.turnsPassed = factoryTurnsPassed;
	candidate.botSpawningFactory.spawnedCount = factorySpawned;
	candidate.botSpawningFactory.maxSpawns = factoryMaxSpawns;

	std::string fieldRandomText;
	std::string abilityRandomText;
	std::string enemyRandomText;
	if (!(inputFile >> std::quoted(fieldRandomText) >> std::quoted(abilityRandomText) >> std::quoted(enemyRandomText))) {
		return false;
	}
	std::istringstream fieldRandomStream(fieldRandomText);
	std::istringstream abilityRandomStream(abilityRandomText);
	std::istringstream enemyRandomStream(enemyRandomText);
	if (!(fieldRandomStream >> candidate.currentGameField.pseudoRandomGenerator) ||
		!(abilityRandomStream >> candidate.abilityRandomGenerator) ||
		!(enemyRandomStream >> candidate.enemyAI.randomGenerator)) {
		return false;
	}

	int fieldWidth = 0;
	int fieldHeight = 0;
	if (!(inputFile >> fieldWidth >> fieldHeight) || fieldWidth != loadedConfig.getMapWidth() ||
		fieldHeight != loadedConfig.getMapHeight()) {
		return false;
	}
	for (int y = 0; y < fieldHeight; y++) {
		for (int x = 0; x < fieldWidth; x++) {
			bool passable = false;
			int movementCost = 0;
			std::size_t statusCount = 0;
			if (!(inputFile >> passable >> movementCost >> statusCount) ||
				movementCost < 1 || movementCost > 3 || statusCount > 2) {
				return false;
			}
			Cell& cell = candidate.currentGameField.mapCellsGrid[y][x];
			cell.isThisCellPassable = passable;
			cell.cellMovementCost = movementCost;
			cell.cellStatuses.clear();
			for (std::size_t i = 0; i < statusCount; i++) {
				bool valid = true;
				std::unique_ptr<RobotStatus> status = readStatus(inputFile, valid);
				if (valid == false || status == nullptr) {
					return false;
				}
				cell.cellStatuses.push_back(std::move(status));
			}
		}
	}

	std::size_t robotCount = 0;
	std::size_t playerIndex = 0;
	if (!(inputFile >> robotCount >> playerIndex) || robotCount < 1 || robotCount > 1000 || playerIndex >= robotCount) {
		return false;
	}
	candidate.allGameRobots.clear();
	candidate.allGameRobots.reserve(robotCount);
	int actualEnemies = 0;
	int actualAllies = 0;
	for (std::size_t i = 0; i < robotCount; i++) {
		bool valid = true;
		std::unique_ptr<Robot> robot = readRobot(inputFile, loadedConfig, fieldWidth, fieldHeight, valid);
		if (valid == false || robot == nullptr) {
			return false;
		}
		if (robot->getFaction() == Robot::Faction::Enemy) actualEnemies++;
		if (robot->getFaction() == Robot::Faction::Ally) actualAllies++;
		candidate.allGameRobots.push_back(std::move(robot));
	}
	if (candidate.allGameRobots[playerIndex]->getFaction() != Robot::Faction::Player) {
		return false;
	}
	for (std::size_t i = 0; i < candidate.allGameRobots.size(); i++) {
		if (i != playerIndex && candidate.allGameRobots[i]->getFaction() == Robot::Faction::Player) {
			return false;
		}
	}
	candidate.mainPlayerPointer = candidate.allGameRobots[playerIndex].get();
	if (actualEnemies != totalEnemies || actualAllies != totalAllies ||
		totalEnemies < 3 || totalAllies < 3 || candidate.allGameRobots.size() !=
		static_cast<std::size_t>(actualEnemies + actualAllies + 1)) {
		return false;
	}
	for (std::size_t i = 0; i < candidate.allGameRobots.size(); i++) {
		Position firstPosition = candidate.allGameRobots[i]->getPosition();
		if (candidate.currentGameField.getCell(firstPosition).isPassable() == false ||
			candidate.botSpawningFactory.contains(firstPosition) == true) {
			return false;
		}
		for (std::size_t j = i + 1; j < candidate.allGameRobots.size(); j++) {
			if (candidate.allGameRobots[j]->isAlive() == true &&
				candidate.allGameRobots[i]->isAlive() == true &&
				candidate.allGameRobots[j]->getPosition() == firstPosition) {
				return false;
			}
		}
	}

	bool factoryDiscovered = false;
	if (!(inputFile >> factoryDiscovered)) {
		return false;
	}
	candidate.visibilitySystem.factoryDiscovered = factoryDiscovered;
	candidate.visibilitySystem.rememberedSpecialCells.assign(fieldHeight,
		std::vector<bool>(fieldWidth, false));
	candidate.visibilitySystem.rememberedStatusCells.assign(fieldHeight,
		std::vector<bool>(fieldWidth, false));
	candidate.visibilitySystem.rememberedStatusNames.assign(fieldHeight,
		std::vector<std::vector<std::string>>(fieldWidth));
	for (int y = 0; y < fieldHeight; y++) {
		for (int x = 0; x < fieldWidth; x++) {
			bool special = false;
			bool statusCell = false;
			std::size_t nameCount = 0;
			if (!(inputFile >> special >> statusCell >> nameCount) || nameCount > 2) {
				return false;
			}
			candidate.visibilitySystem.rememberedSpecialCells[y][x] = special;
			candidate.visibilitySystem.rememberedStatusCells[y][x] = statusCell;
			for (std::size_t i = 0; i < nameCount; i++) {
				std::string statusName;
				if (!(inputFile >> std::quoted(statusName))) {
					return false;
				}
				candidate.visibilitySystem.rememberedStatusNames[y][x].push_back(statusName);
			}
		}
	}

	std::string extraData;
	if (inputFile >> extraData) {
		return false;
	}
	candidate.visibilitySystem.update(*candidate.mainPlayerPointer);
	return true;
}

void SaveSystem::copyCandidate(Game& target, Game& candidate) const {
	std::size_t playerIndex = 0;
	for (std::size_t i = 0; i < candidate.allGameRobots.size(); i++) {
		if (candidate.allGameRobots[i].get() == candidate.mainPlayerPointer) {
			playerIndex = i;
			break;
		}
	}
	target.gameConfig = candidate.gameConfig;
	target.currentGameField = std::move(candidate.currentGameField);
	target.botSpawningFactory = candidate.botSpawningFactory;
	target.allGameRobots = std::move(candidate.allGameRobots);
	target.mainPlayerPointer = target.allGameRobots[playerIndex].get();
	target.enemyAI = candidate.enemyAI;
	target.currentTurnCounter = candidate.currentTurnCounter;
	target.totalEnemiesCount = candidate.totalEnemiesCount;
	target.totalAlliesCount = candidate.totalAlliesCount;
	target.turnsSinceAllySpawn = candidate.turnsSinceAllySpawn;
	target.pendingRankRewards = candidate.pendingRankRewards;
	target.currentGameState = candidate.currentGameState;
	target.gameNotificationText = candidate.gameNotificationText;
	target.abilityRandomGenerator = candidate.abilityRandomGenerator;
	target.difficultyModifierSystem = candidate.difficultyModifierSystem;
	target.isFixedLayout = candidate.isFixedLayout;
	target.visibilitySystem.rememberedSpecialCells = std::move(candidate.visibilitySystem.rememberedSpecialCells);
	target.visibilitySystem.rememberedStatusCells = std::move(candidate.visibilitySystem.rememberedStatusCells);
	target.visibilitySystem.rememberedStatusNames = std::move(candidate.visibilitySystem.rememberedStatusNames);
	target.visibilitySystem.factoryDiscovered = candidate.visibilitySystem.factoryDiscovered;
}