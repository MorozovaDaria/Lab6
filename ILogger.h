#pragma once
#include <memory>
#include "LogEvent.h"
#include "ILogFormatter.h"

class ILogger {
public:
	virtual ~ILogger() = default;
	virtual void log(const LogEvent& event) = 0;
	virtual void setFormatter(std::unique_ptr<ILogFormatter> formatter) = 0;
};