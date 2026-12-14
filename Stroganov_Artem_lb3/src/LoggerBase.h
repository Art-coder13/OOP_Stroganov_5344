#ifndef LOGGER_BASE_H
#define LOGGER_BASE_H

#include <string>
#include "LogLevel.h"

class LoggerBase {
public:
	virtual ~LoggerBase() = default;
	virtual void setEnabledMask(int mask) = 0;
	virtual void log(LogLevel level, const std::string& message) const = 0;
};

#endif