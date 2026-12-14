#include "GameConfig.h"
#include "Cell.h"
#include <fstream>
#include <map>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

GameConfig::GameConfig() {
	setDefaults();
}

GameConfig::GameConfig(int width, int height, int spawnInterval) {
	setDefaults();
	mapWidth = width;
	mapHeight = height;
	factorySpawnInterval = spawnInterval;
	if (checkValues() == false) {
		throw std::invalid_argument("Параметры игрового поля выходят за допустимые пределы.");
	}
}

void GameConfig::setDefaults() {
	mapWidth = 16;
	mapHeight = 12;
	factorySpawnInterval = 5;
	factoryMaxSpawns = 4;
	energyRecovery = 3;
	maxActiveAllies = 4;
	allySpawnInterval = 3;

	playerHealth = 40;
	playerAttack = 6;
	playerEnergy = 20;
	playerSpeed = 3;
	playerVisibility = 4;

	enemyHealth = 14;
	enemyAttack = 4;
	enemyEnergy = 12;
	enemySpeed = 2;
	enemyVisibility = 3;
	enemyInitialRank = 1;

	allyHealth = 22;
	allyAttack = 4;
	allyEnergy = 12;
	allySpeed = 2;
	allyVisibility = 3;

	areaAttackEnergy = 6;
	rangedAttackEnergy = 7;
	rangedAttackDamage = 8;
	healingEnergy = 6;
	healingAmount = 10;
	teleportEnergy = 8;
	areaAttackRadius = 1;
	rangedAttackRange = 3;
	teleportRange = 5;
	enemyRankHealthIncrease = 2;
	enemyRankAttackIncrease = 1;
	areaRadiusUpgrade = 1;
	rangedDamageUpgrade = 4;
	healingUpgrade = 5;
	teleportEnergyDecrease = 1;
	enemyRandomMoveDistance = 6;
	enemyRandomMoveChance = 25;

	slowTurns = 1;
	burningTurns = 2;
	burningDamage = 3;
	shieldMin = 3;
	shieldMax = 8;
	cellOneStatusChance = 30;
	cellTwoStatusChance = 5;
	itemStatusChance = 8;
	wallTerrainChance = 14;
	slowTerrainChance = 26;
	slowCostMin = 2;
	slowCostMax = 3;
	friendlyHealAmount = 8;
	initialExperienceForRank = 15;
	experiencePerEnemy = 10;
	rankHealthIncrease = 5;
	rankAttackIncrease = 1;
	rankEnergyIncrease = 2;
	rankExperienceIncrease = 5;
	speedRankInterval = 2;

	healthItemAmount = 15;
	energyItemAmount = 10;
	attackBoostAmount = 3;
	attackBoostTurns = 3;
}

void GameConfig::setMapDimensions(int width, int height) {
	GameConfig updatedConfig = *this;
	updatedConfig.mapWidth = width;
	updatedConfig.mapHeight = height;
	if (updatedConfig.checkValues() == false) {
		throw std::invalid_argument("Размеры игрового поля должны быть от 8 до 30 клеток.");
	}
	*this = updatedConfig;
}

GameConfig GameConfig::forLevel(int levelIncrease) const {
	if (levelIncrease < 0) {
		throw std::invalid_argument("Увеличение уровня не может быть отрицательным.");
	}
	levelIncrease = std::min(levelIncrease, 100000);
	GameConfig result = *this;
	const int maximumValue = std::numeric_limits<int>::max();
	auto increaseValue = [](int value, int increase) {
		if (value > maximumValue - increase) {
			return maximumValue;
		}
		return value + increase;
	};
	result.enemyHealth = increaseValue(result.enemyHealth, levelIncrease * 3);
	result.enemyAttack = increaseValue(result.enemyAttack, levelIncrease);
	result.enemyInitialRank = std::min(10, result.enemyInitialRank + levelIncrease);
	result.enemyRankHealthIncrease = increaseValue(result.enemyRankHealthIncrease, levelIncrease / 2);
	result.enemyRankAttackIncrease = increaseValue(result.enemyRankAttackIncrease, levelIncrease / 3);
	result.factoryMaxSpawns = increaseValue(result.factoryMaxSpawns, levelIncrease / 2);
	result.cellOneStatusChance = std::min(70, result.cellOneStatusChance + levelIncrease * 2);
	result.cellTwoStatusChance = std::min(20, result.cellTwoStatusChance + levelIncrease);
	result.wallTerrainChance = std::min(35, result.wallTerrainChance + levelIncrease);
	result.slowTerrainChance = std::min(45, result.slowTerrainChance + levelIncrease / 2);
	result.mapWidth = std::min(30, result.mapWidth + levelIncrease / 3);
	result.mapHeight = std::min(30, result.mapHeight + levelIncrease / 3);
	if (result.checkValues() == false) {
		throw std::invalid_argument("Не удалось сформировать допустимые настройки уровня.");
	}
	return result;
}

void GameConfig::applyDifficultyMultiplier(double multiplier) {
	if (std::isfinite(multiplier) == false || multiplier <= 0.0) {
		throw std::invalid_argument("Множитель сложности должен быть положительным числом.");
	}
	GameConfig updatedConfig = *this;
	const double maximumValue = static_cast<double>(std::numeric_limits<int>::max());
	updatedConfig.enemyHealth = std::max(1, static_cast<int>(std::min(maximumValue, updatedConfig.enemyHealth * multiplier)));
	updatedConfig.enemyAttack = std::max(1, static_cast<int>(std::min(maximumValue, updatedConfig.enemyAttack * multiplier)));
	updatedConfig.enemyRankHealthIncrease = std::max(1, static_cast<int>(std::min(maximumValue, updatedConfig.enemyRankHealthIncrease * multiplier)));
	updatedConfig.enemyRankAttackIncrease = std::max(1, static_cast<int>(std::min(maximumValue, updatedConfig.enemyRankAttackIncrease * multiplier)));
	if (updatedConfig.checkValues() == false) {
		throw std::invalid_argument("Настройки сложности выходят за допустимые пределы.");
	}
	*this = updatedConfig;
}

bool GameConfig::checkValues() const {
	if (mapWidth < 8 || mapWidth > 30 || mapHeight < 8 || mapHeight > 30) return false;
	if (factorySpawnInterval < 1 || factoryMaxSpawns < 0 || energyRecovery < 0 || maxActiveAllies < 0 || allySpawnInterval < 1) return false;
	if (playerHealth < 1 || playerAttack < 1 || playerEnergy < 0 || playerSpeed < 1 || playerVisibility < 1) return false;
	if (enemyHealth < 1 || enemyAttack < 1 || enemyEnergy < 0 || enemySpeed < 1 || enemyVisibility < 1 ||
		enemyInitialRank < 1 || enemyInitialRank > 50) return false;
	if (allyHealth < 1 || allyAttack < 1 || allyEnergy < 0 || allySpeed < 1 || allyVisibility < 1) return false;
	if (areaAttackEnergy < 1 || rangedAttackEnergy < 1 || rangedAttackDamage < 1 || healingEnergy < 1 || healingAmount < 1 || 
        teleportEnergy < 1 || areaAttackRadius < 1 || rangedAttackRange < 1 || teleportRange < 1 || enemyRankHealthIncrease < 0 || enemyRankAttackIncrease < 0 || areaRadiusUpgrade < 1 ||
		rangedDamageUpgrade < 1 || healingUpgrade < 1 || teleportEnergyDecrease < 1 ||
		enemyRandomMoveDistance < 0 || enemyRandomMoveChance < 0 || enemyRandomMoveChance > 100) return false;
	if (slowTurns < 1 || burningTurns < 1 || burningDamage < 1 || shieldMin < 1 || shieldMax < shieldMin) return false;
	if (cellOneStatusChance < 0 || cellOneStatusChance > 100 ||
		cellTwoStatusChance < 0 || cellTwoStatusChance > 100 ||
		cellOneStatusChance > 100 - cellTwoStatusChance) return false;
	if (itemStatusChance < 0 || itemStatusChance > 100) return false;
	if (wallTerrainChance < 0 || wallTerrainChance > 100 ||
		slowTerrainChance < 0 || slowTerrainChance > 100 ||
		wallTerrainChance > 100 - slowTerrainChance || slowCostMin < Cell::MIN_MOVEMENT_COST ||
		slowCostMax > Cell::MAX_MOVEMENT_COST || slowCostMax < slowCostMin || friendlyHealAmount < 1 ||
		initialExperienceForRank < 1 || experiencePerEnemy < 1 ||
		rankHealthIncrease < 1 || rankAttackIncrease < 1 ||
		rankEnergyIncrease < 0 || rankExperienceIncrease < 0 || speedRankInterval < 1) return false;
	if (healthItemAmount < 1 || energyItemAmount < 1 || attackBoostAmount < 1 || attackBoostTurns < 1) return false;
	return true;
}

bool GameConfig::loadFromFile(const std::string& fileName, std::string& warning) {
	std::ifstream inputFile(fileName);
	if (!inputFile.is_open()) {
		warning = "Не удалось открыть " + fileName + ". Используются настройки по умолчанию.";
		return false;
	}

	GameConfig loaded;
	std::map<std::string, int*> values;
	values["map_width"] = &loaded.mapWidth;
	values["map_height"] = &loaded.mapHeight;
	values["factory_spawn_interval"] = &loaded.factorySpawnInterval;
	values["factory_max_spawns"] = &loaded.factoryMaxSpawns;
	values["energy_recovery"] = &loaded.energyRecovery;
	values["max_active_allies"] = &loaded.maxActiveAllies;
	values["ally_spawn_interval"] = &loaded.allySpawnInterval;
	values["player_health"] = &loaded.playerHealth;
	values["player_attack"] = &loaded.playerAttack;
	values["player_energy"] = &loaded.playerEnergy;
	values["player_speed"] = &loaded.playerSpeed;
	values["player_visibility"] = &loaded.playerVisibility;
	values["enemy_health"] = &loaded.enemyHealth;
	values["enemy_attack"] = &loaded.enemyAttack;
	values["enemy_energy"] = &loaded.enemyEnergy;
	values["enemy_speed"] = &loaded.enemySpeed;
	values["enemy_visibility"] = &loaded.enemyVisibility;
	values["enemy_initial_rank"] = &loaded.enemyInitialRank;
	values["ally_health"] = &loaded.allyHealth;
	values["ally_attack"] = &loaded.allyAttack;
	values["ally_energy"] = &loaded.allyEnergy;
	values["ally_speed"] = &loaded.allySpeed;
	values["ally_visibility"] = &loaded.allyVisibility;
	values["area_attack_energy"] = &loaded.areaAttackEnergy;
	values["ranged_attack_energy"] = &loaded.rangedAttackEnergy;
	values["ranged_attack_damage"] = &loaded.rangedAttackDamage;
	values["healing_energy"] = &loaded.healingEnergy;
	values["healing_amount"] = &loaded.healingAmount;
	values["teleport_energy"] = &loaded.teleportEnergy;
	values["area_attack_radius"] = &loaded.areaAttackRadius;
	values["ranged_attack_range"] = &loaded.rangedAttackRange;
	values["teleport_range"] = &loaded.teleportRange;
	values["enemy_rank_health_increase"] = &loaded.enemyRankHealthIncrease;
	values["enemy_rank_attack_increase"] = &loaded.enemyRankAttackIncrease;
	values["area_radius_upgrade"] = &loaded.areaRadiusUpgrade;
	values["ranged_damage_upgrade"] = &loaded.rangedDamageUpgrade;
	values["healing_upgrade"] = &loaded.healingUpgrade;
	values["teleport_energy_decrease"] = &loaded.teleportEnergyDecrease;
	values["enemy_random_move_distance"] = &loaded.enemyRandomMoveDistance;
	values["enemy_random_move_chance"] = &loaded.enemyRandomMoveChance;
	values["slow_turns"] = &loaded.slowTurns;
	values["burning_turns"] = &loaded.burningTurns;
	values["burning_damage"] = &loaded.burningDamage;
	values["shield_min"] = &loaded.shieldMin;
	values["shield_max"] = &loaded.shieldMax;
	values["cell_one_status_chance"] = &loaded.cellOneStatusChance;
	values["cell_two_status_chance"] = &loaded.cellTwoStatusChance;
	values["item_status_chance"] = &loaded.itemStatusChance;
	values["wall_terrain_chance"] = &loaded.wallTerrainChance;
	values["slow_terrain_chance"] = &loaded.slowTerrainChance;
	values["slow_cost_min"] = &loaded.slowCostMin;
	values["slow_cost_max"] = &loaded.slowCostMax;
	values["friendly_heal_amount"] = &loaded.friendlyHealAmount;
	values["initial_experience_for_rank"] = &loaded.initialExperienceForRank;
	values["experience_per_enemy"] = &loaded.experiencePerEnemy;
	values["rank_health_increase"] = &loaded.rankHealthIncrease;
	values["rank_attack_increase"] = &loaded.rankAttackIncrease;
	values["rank_energy_increase"] = &loaded.rankEnergyIncrease;
	values["rank_experience_increase"] = &loaded.rankExperienceIncrease;
	values["speed_rank_interval"] = &loaded.speedRankInterval;
	values["health_item_amount"] = &loaded.healthItemAmount;
	values["energy_item_amount"] = &loaded.energyItemAmount;
	values["attack_boost_amount"] = &loaded.attackBoostAmount;
	values["attack_boost_turns"] = &loaded.attackBoostTurns;

	std::string line;
	while (std::getline(inputFile, line)) {
		if (line.empty() || line[0] == '#') continue;
		std::size_t separator = line.find('=');
		if (separator == std::string::npos) {
			warning = "Некорректная строка в " + fileName + ". Используются настройки по умолчанию.";
			return false;
		}
		std::string key = line.substr(0, separator);
		std::string valueText = line.substr(separator + 1);
		std::istringstream valueStream(valueText);
		int value = 0;
		std::string extra;
		if (valueStream >> value && !(valueStream >> extra) && values.count(key) > 0) {
			*values[key] = value;
		} else {
			warning = "Неизвестный параметр или неверное значение в " + fileName + ". Используются настройки по умолчанию.";
			return false;
		}
	}

	if (!loaded.checkValues()) {
		warning = "Значения в " + fileName + " выходят за допустимые пределы. Используются настройки по умолчанию.";
		return false;
	}

	*this = loaded;
	warning.clear();
	return true;
}