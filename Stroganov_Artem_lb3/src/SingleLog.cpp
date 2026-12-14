#include "SingleLog.h"
#include <fstream>

void SingleLog::write(LogLevel, const std::string& message) const {
	std::ofstream logFile("game.log", std::ios::app);
	if (logFile.is_open()) {
		logFile << message << '\n';
	}
}