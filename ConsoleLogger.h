#pragma once
#include "ILogger.h"
#include <memory>

class ConsoleLogger : public ILogger {
private:
    std::unique_ptr<ILogFormatter> formatter_;

public:
    ConsoleLogger();
    explicit ConsoleLogger(std::unique_ptr<ILogFormatter> formatter);

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};
