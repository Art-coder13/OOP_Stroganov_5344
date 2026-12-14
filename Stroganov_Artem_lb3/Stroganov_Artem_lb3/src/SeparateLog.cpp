#include "SeparateLog.h"

#include <fstream>

void SeparateLog::write(LogLevel level, const std::string& message) const {
	bool isError = level == LogLevel::ProgramError || level == LogLevel::GameError;
	std::ofstream logFile(isError ? "errors.log" : "information.log", std::ios::app);
	if (logFile.is_open()) {
		logFile << message << '\n';
	}
}