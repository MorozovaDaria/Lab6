#pragma once
#include <string>
#include <memory>
#include "CommandCenter.h"
#include "StationMemento.h"

class StationSaver {
public:
    static bool save(const CommandCenter& center, const std::string& filename);
};