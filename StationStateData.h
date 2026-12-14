#pragma once
#include <string>

struct StationStateData {
    size_t maxModules = 0;
    size_t currentModules = 0;
    std::string environmentType = "EarthOrbit";
    std::string saveTimestamp;
};