#ifndef GAME_CONFIG_H
#define GAME_CONFIG_H

#include <string>

class GameConfig {
	friend class SaveSystem;
public:
	GameConfig();
	GameConfig(int width, int height, int spawnInterval);
	bool loadFromFile(const std::string& fileName, std::string& warning);
	void setMapDimensions(int width, int height);
	GameConfig forLevel(int levelIncrease) const;
	void applyDifficultyMultiplier(double multiplier);
	int getMapWidth() const { return mapWidth; }
	int getMapHeight() const { return mapHeight; }
	int getFactorySpawnInterval() const { return factorySpawnInterval; }
	int getFactoryMaxSpawns() const { return factoryMaxSpawns; }
	int getEnergyRecovery() const { return energyRecovery; }
	int getMaxActiveAllies() const { return maxActiveAllies; }
	int getAllySpawnInterval() const { return allySpawnInterval; }
	int getPlayerHealth() const { return playerHealth; }
	int getPlayerAttack() const { return playerAttack; }
	int getPlayerEnergy() const { return playerEnergy; }
	int getPlayerSpeed() const { return playerSpeed; }
	int getPlayerVisibility() const { return playerVisibility; }
	int getEnemyHealth() const { return enemyHealth; }
	int getEnemyAttack() const { return enemyAttack; }
	int getEnemyEnergy() const { return enemyEnergy; }
	int getEnemySpeed() const { return enemySpeed; }
	int getEnemyVisibility() const { return enemyVisibility; }
	int getEnemyInitialRank() const { return enemyInitialRank; }
	int getAllyHealth() const { return allyHealth; }
	int getAllyAttack() const { return allyAttack; }
	int getAllyEnergy() const { return allyEnergy; }
	int getAllySpeed() const { return allySpeed; }
	int getAllyVisibility() const { return allyVisibility; }
	int getAreaAttackEnergy() const { return areaAttackEnergy; }
	int getRangedAttackEnergy() const { return rangedAttackEnergy; }
	int getRangedAttackDamage() const { return rangedAttackDamage; }
	int getHealingEnergy() const { return healingEnergy; }
	int getHealingAmount() const { return healingAmount; }
	int getTeleportEnergy() const { return teleportEnergy; }
	int getAreaAttackRadius() const { return areaAttackRadius; }
	int getRangedAttackRange() const { return rangedAttackRange; }
	int getTeleportRange() const { return teleportRange; }
	int getEnemyRankHealthIncrease() const { return enemyRankHealthIncrease; }
	int getEnemyRankAttackIncrease() const { return enemyRankAttackIncrease; }
	int getAreaRadiusUpgrade() const { return areaRadiusUpgrade; }
	int getRangedDamageUpgrade() const { return rangedDamageUpgrade; }
	int getHealingUpgrade() const { return healingUpgrade; }
	int getTeleportEnergyDecrease() const { return teleportEnergyDecrease; }
	int getEnemyRandomMoveDistance() const { return enemyRandomMoveDistance; }
	int getEnemyRandomMoveChance() const { return enemyRandomMoveChance; }
	int getSlowTurns() const { return slowTurns; }
	int getBurningTurns() const { return burningTurns; }
	int getBurningDamage() const { return burningDamage; }
	int getShieldMin() const { return shieldMin; }
	int getShieldMax() const { return shieldMax; }
	int getCellOneStatusChance() const { return cellOneStatusChance; }
	int getCellTwoStatusChance() const { return cellTwoStatusChance; }
	int getItemStatusChance() const { return itemStatusChance; }
	int getWallTerrainChance() const { return wallTerrainChance; }
	int getSlowTerrainChance() const { return slowTerrainChance; }
	int getSlowCostMin() const { return slowCostMin; }
	int getSlowCostMax() const { return slowCostMax; }
	int getFriendlyHealAmount() const { return friendlyHealAmount; }
	int getInitialExperienceForRank() const { return initialExperienceForRank; }
	int getExperiencePerEnemy() const { return experiencePerEnemy; }
	int getRankHealthIncrease() const { return rankHealthIncrease; }
	int getRankAttackIncrease() const { return rankAttackIncrease; }
	int getRankEnergyIncrease() const { return rankEnergyIncrease; }
	int getRankExperienceIncrease() const { return rankExperienceIncrease; }
	int getSpeedRankInterval() const { return speedRankInterval; }
	int getHealthItemAmount() const { return healthItemAmount; }
	int getEnergyItemAmount() const { return energyItemAmount; }
	int getAttackBoostAmount() const { return attackBoostAmount; }
	int getAttackBoostTurns() const { return attackBoostTurns; }

private:
	int mapWidth;
	int mapHeight;
	int factorySpawnInterval;
	int factoryMaxSpawns;
	int energyRecovery;
	int maxActiveAllies;
	int allySpawnInterval;
	int playerHealth;
	int playerAttack;
	int playerEnergy;
	int playerSpeed;
	int playerVisibility;
	int enemyHealth;
	int enemyAttack;
	int enemyEnergy;
	int enemySpeed;
	int enemyVisibility;
	int enemyInitialRank;
	int allyHealth;
	int allyAttack;
	int allyEnergy;
	int allySpeed;
	int allyVisibility;
	int areaAttackEnergy;
	int rangedAttackEnergy;
	int rangedAttackDamage;
	int healingEnergy;
	int healingAmount;
	int teleportEnergy;
	int areaAttackRadius;
	int rangedAttackRange;
	int teleportRange;
	int enemyRankHealthIncrease;
	int enemyRankAttackIncrease;
	int areaRadiusUpgrade;
	int rangedDamageUpgrade;
	int healingUpgrade;
	int teleportEnergyDecrease;
	int enemyRandomMoveDistance;
	int enemyRandomMoveChance;
	int slowTurns;
	int burningTurns;
	int burningDamage;
	int shieldMin;
	int shieldMax;
	int cellOneStatusChance;
	int cellTwoStatusChance;
	int itemStatusChance;
	int wallTerrainChance;
	int slowTerrainChance;
	int slowCostMin;
	int slowCostMax;
	int friendlyHealAmount;
	int initialExperienceForRank;
	int experiencePerEnemy;
	int rankHealthIncrease;
	int rankAttackIncrease;
	int rankEnergyIncrease;
	int rankExperienceIncrease;
	int speedRankInterval;
	int healthItemAmount;
	int energyItemAmount;
	int attackBoostAmount;
	int attackBoostTurns;
	void setDefaults();
	bool checkValues() const;
};

#endif