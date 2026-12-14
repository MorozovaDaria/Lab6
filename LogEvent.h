#pragma once
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

enum class LogLevel {
    INFO,
    WARNING,
    ERR,        
    ALERT
};

struct LogEvent {
    std::string timestamp;
    LogLevel level;
    std::string source;
    std::string message;

    LogEvent(LogLevel lvl, const std::string& src, const std::string& msg);

    static std::string levelToString(LogLevel level);
    static std::string getCurrentTimestamp();
};