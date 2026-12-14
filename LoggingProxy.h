#pragma once
#include <string>
#include <memory>
#include "LogEvent.h"
#include "ILogger.h"
#include "ILogFormatter.h"

class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger_;
    std::string currentFormatType_ = "text"; 

    static LoggingProxy* instance_;

public:
    LoggingProxy();

    static void log(const std::string& source, const std::string& message);

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;

    void setLogger(std::unique_ptr<ILogger> logger);
    void setLoggerFromString(const std::string& type, const std::string& filename = "");
    void setFormatterFromString(const std::string& type);

    void info(const std::string& source, const std::string& message);
    void warning(const std::string& source, const std::string& message);
    void error(const std::string& source, const std::string& message);
    void alert(const std::string& source, const std::string& message);

    static LoggingProxy& getInstance();
    static void setInstance(LoggingProxy* proxy);
};