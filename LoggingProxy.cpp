#include "LoggingProxy.h"
#include "ConsoleLogger.h"
#include "FileLogger.h"
#include "NullLogger.h"
#include "FormatterFactory.h"
#include <iostream>

LoggingProxy* LoggingProxy::instance_ = nullptr;

LoggingProxy::LoggingProxy()
    : currentLogger_(std::make_unique<ConsoleLogger>())
{
    currentLogger_->setFormatter(FormatterFactory::createFormatter(currentFormatType_));
}

void LoggingProxy::log(const std::string& source, const std::string& message) {
    if (instance_) {
        instance_->info(source, message);
    }
    else {
        std::cout << "[" << source << "] " << message << std::endl;
    }
}

void LoggingProxy::log(const LogEvent& event) {
    if (currentLogger_) {
        currentLogger_->log(event);
    }
}

void LoggingProxy::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    if (currentLogger_ && formatter) {
        currentLogger_->setFormatter(std::move(formatter));
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    currentLogger_ = std::move(logger);

    if (currentLogger_) {
        
        currentLogger_->setFormatter(FormatterFactory::createFormatter(currentFormatType_));
    }
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    if (type == "console") {
        setFormatterFromString("text");
        setLogger(std::make_unique<ConsoleLogger>());
        std::cout << "[LoggingProxy] Logger switched to CONSOLE\n";
    }
    else if (type == "file") {
        std::string name = filename.empty() ? "station.log" : filename;
        setLogger(std::make_unique<FileLogger>(name));
        std::cout << "[LoggingProxy] Logger switched to FILE: " << name << "\n";
    }
    else if (type == "null") {
        setLogger(std::make_unique<NullLogger>());
        std::cout << "[LoggingProxy] Logger switched to NULL (logging disabled)\n";
    }
}

void LoggingProxy::setFormatterFromString(const std::string& type) {
    currentFormatType_ = type;
    if (currentLogger_) {
        currentLogger_->setFormatter(FormatterFactory::createFormatter(type));
    }
}

void LoggingProxy::info(const std::string& source, const std::string& message) {
    log(LogEvent(LogLevel::INFO, source, message));
}

void LoggingProxy::warning(const std::string& source, const std::string& message) {
    log(LogEvent(LogLevel::WARNING, source, message));
}

void LoggingProxy::error(const std::string& source, const std::string& message) {
    log(LogEvent(LogLevel::ERR, source, message));
}

void LoggingProxy::alert(const std::string& source, const std::string& message) {
    log(LogEvent(LogLevel::ALERT, source, message));
}

LoggingProxy& LoggingProxy::getInstance() {
    if (!instance_) {
        static LoggingProxy defaultInstance;
        instance_ = &defaultInstance;
    }
    return *instance_;
}

void LoggingProxy::setInstance(LoggingProxy* proxy) {
    instance_ = proxy;
}