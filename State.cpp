#include "State.h"
#include <sstream>

namespace SimulationCommands {

    std::string firstWord(const std::string& cmd) {
        std::istringstream iss(cmd);
        std::string word;
        iss >> word;
        return word;
    }

    bool isGameAction(const std::string& word) {
        static const char* actions[] = {
            "build", "activate", "deactivate", "move", "repair", "energy", "research", "next_turn"
        };
        for (const char* action : actions) {
            if (word == action) return true;
        }
        return false;
    }

    bool isInfo(const std::string& word) {
        static const char* infos[] = {
            "status", "help", "save", "load", "set_logger", "set_format"
        };
        for (const char* info : infos) {
            if (word == info) return true;
        }
        return false;
    }
}