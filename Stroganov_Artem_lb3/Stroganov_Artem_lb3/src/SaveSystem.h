#ifndef SAVE_SYSTEM_H
#define SAVE_SYSTEM_H

#include <cstddef>
#include <istream>
#include <memory>
#include <ostream>
#include <string>

class Game;
class GameConfig;
class Robot;
class RobotAbility;
class RobotStatus;

class SaveSystem {
public:
	bool save(const Game& game, const std::string& fileName,
		std::size_t levelNumber, const std::string& campaignMode, std::string& errorMessage) const;
	bool load(Game& game, const std::string& fileName,
		std::size_t& levelNumber, const std::string& expectedCampaignMode, std::string& errorMessage) const;
	bool getCampaignMode(const std::string& fileName, std::string& campaignMode,
		std::string& errorMessage) const;

private:
	void writeConfig(std::ostream& outputFile, const GameConfig& config) const;
	bool readConfig(std::istream& inputFile, GameConfig& config) const;
	void writeStatus(std::ostream& outputFile, const RobotStatus& status) const;
	std::unique_ptr<RobotStatus> readStatus(std::istream& inputFile, bool& valid) const;
	void writeAbility(std::ostream& outputFile, const RobotAbility& ability) const;
	std::unique_ptr<RobotAbility> readAbility(std::istream& inputFile, bool& valid) const;
	void writeRobot(std::ostream& outputFile, const Robot& robot) const;
	std::unique_ptr<Robot> readRobot(std::istream& inputFile, const GameConfig& config,
		int fieldWidth, int fieldHeight, bool& valid) const;
	bool readCandidate(std::istream& inputFile, Game& candidate) const;
	void copyCandidate(Game& target, Game& candidate) const;
};

#endif