#ifndef SEPARATE_LOG_H
#define SEPARATE_LOG_H
#include <string>
#include "LogLevel.h"

class SeparateLog {
public:
	void write(LogLevel level, const std::string& message) const;
};

#endif