#ifndef SINGLE_LOG_H
#define SINGLE_LOG_H
#include <string>
#include "LogLevel.h"

class SingleLog {
public:
	void write(LogLevel level, const std::string& message) const;
};

#endif