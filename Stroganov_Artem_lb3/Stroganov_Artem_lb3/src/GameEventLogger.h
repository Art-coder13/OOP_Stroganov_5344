#ifndef GAME_EVENT_LOGGER_H
#define GAME_EVENT_LOGGER_H
#include <string>
#include "LogLevel.h"

class LoggerBase;

class GameEventLogger {
public:
	GameEventLogger();
	void setLogger(LoggerBase* logger);
	void log(LogLevel level, const std::string& message) const;
private:
	LoggerBase* targetLogger;
};

#endif