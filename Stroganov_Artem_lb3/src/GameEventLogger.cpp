#include "GameEventLogger.h"

#include "LoggerBase.h"

GameEventLogger::GameEventLogger() : targetLogger(nullptr) {}

void GameEventLogger::setLogger(LoggerBase* logger) {
	targetLogger = logger;
}

void GameEventLogger::log(LogLevel level, const std::string& message) const {
	if (targetLogger != nullptr && message.empty() == false) {
		targetLogger->log(level, message);
	}
}