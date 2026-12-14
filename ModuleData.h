#pragma once
#include <string>

struct ModuleData {
    std::string type;
    int id = 0;
    std::string name;
    int durability = 100;
    bool isActive = false;
    int position = 0;
    int effectiveness = 100;
    int energyConsumption = 0;
    int capacity = 0;
};