#include "CsvFormatter.h"
#include <sstream>
#include <algorithm>

std::string CsvFormatter::sanitize(const std::string& str) {
    std::string result = str;
    std::replace(result.begin(), result.end(), ';', ' ');
    std::replace(result.begin(), result.end(), '\n', ' ');
    std::replace(result.begin(), result.end(), '\r', ' ');
    return result;
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << event.timestamp << ";"
        << LogEvent::levelToString(event.level) << ";"
        << sanitize(event.source) << ";"
        << sanitize(event.message);
    return oss.str();
}