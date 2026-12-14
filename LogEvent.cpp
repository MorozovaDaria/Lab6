#include "LogEvent.h"

LogEvent::LogEvent(LogLevel lvl, const std::string& src, const std::string& msg)
    : level(lvl), source(src), message(msg)
{
    timestamp = getCurrentTimestamp();
}

std::string LogEvent::levelToString(LogLevel level) {
    switch (level) {
    case LogLevel::INFO:    return "INFO";
    case LogLevel::WARNING: return "WARNING";
    case LogLevel::ERR:     return "ERROR";   
    case LogLevel::ALERT:   return "ALERT";
    default:                return "INFO";
    }
}

std::string LogEvent::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}