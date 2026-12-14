#include "JsonFormatter.h"
#include <sstream>

std::string JsonFormatter::escape(const std::string& str) {
    std::string result;
    for (char c : str) {
        switch (c) {
        case '\"': result += "\\\""; break;
        case '\\': result += "\\\\"; break;
        case '\n': result += "\\n";  break;
        case '\r': result += "\\r";  break;
        case '\t': result += "\\t";  break;
        default:   result += c;      break;
        }
    }
    return result;
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "{"
        << "\"timestamp\":\"" << escape(event.timestamp) << "\","
        << "\"level\":\"" << LogEvent::levelToString(event.level) << "\","
        << "\"source\":\"" << escape(event.source) << "\","
        << "\"message\":\"" << escape(event.message) << "\""
        << "}";
    return oss.str();
}