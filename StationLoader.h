#pragma once
#include <string>
#include "StationMemento.h"

class StationLoader {
public: 
    static StationMemento load(const std::string& filename);
};