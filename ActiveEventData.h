#pragma once
#include <string>

struct ActiveEventData {
    std::string type;
    int strength = 0;
    int remainingTime = 0;
    int affectedModuleIndex = -1;
};