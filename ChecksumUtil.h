#pragma once
#include <string>

class ChecksumUtil {
public:
    static unsigned int calculate(const std::string& data);
};