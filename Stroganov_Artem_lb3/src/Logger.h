#ifndef LOGGER_H
#define LOGGER_H

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include "LogLevel.h"
#include "LoggerBase.h"

template <typename FilePolicy>
class Logger : public LoggerBase {
public:
	Logger() : enabledMask(15) {}

	void setEnabledMask(int mask) override {
		enabledMask = mask < 0 || mask > 15 ? 15 : mask;
	}
	void log(LogLevel level, const std::string& message) const override {
		int levelMask = getLevelMask(level);
		if ((enabledMask & levelMask) == 0) {
			return;
		}
		FilePolicy policy;
		policy.write(level, makeEntry(level, message));
	}

private:
	int enabledMask;
	int getLevelMask(LogLevel level) const {
		return 1 << (static_cast<int>(level) - 1);
	}
	std::string makeEntry(LogLevel level, const std::string& message) const {
		const char* levelName = "INFO";
		if (level == LogLevel::GameInfo) levelName = "GAME";
		if (level == LogLevel::ProgramError) levelName = "PROGRAM_ERROR";
		if (level == LogLevel::GameError) levelName = "GAME_ERROR";
		std::time_t currentTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
		std::tm localTime = *std::localtime(&currentTime);
		std::ostringstream result;
		result << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << " [" << levelName << "] " << message;
		return result.str();
	}
};

#endif