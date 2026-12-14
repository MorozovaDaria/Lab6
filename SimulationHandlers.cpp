#include "SimulationHandlers.h"
#include "StationFacade.h"
#include "IGameSimulation.h"
#include "StationSimulation.h"
#include "ScienceMissionRules.h"
#include "SurvivalRules.h"
#include "State.h"
#include <sstream>
#include <iostream>

namespace {
    IGameSimulation* createSimulation(std::shared_ptr<StationFacade> facade, const std::string& mode, int players) {
        if (mode == "science" && players == 1) return &StationSimulation<ScienceMissionRules, 1>::getInstance(facade);
        if (mode == "science" && players == 2) return &StationSimulation<ScienceMissionRules, 2>::getInstance(facade);
        if (mode == "survival" && players == 1) return &StationSimulation<SurvivalRules, 1>::getInstance(facade);
        if (mode == "survival" && players == 2) return &StationSimulation<SurvivalRules, 2>::getInstance(facade);
        return nullptr;
    }
}

StartSimulationHandler::StartSimulationHandler(std::shared_ptr<StationFacade> facade) : Handler(facade) {
}

bool StartSimulationHandler::handle(const std::string& cmd) {
    std::istringstream iss(cmd);
    std::string action, mode;
    int players = 0;

    if (!(iss >> action) || action != "start_simulation") {
        return next_ ? next_->handle(cmd) : false;
    }
    if (!(iss >> mode >> players) || (mode != "science" && mode != "survival") || (players != 1 && players != 2)) {
        std::cout << "Использование: start_simulation <science|survival> <1|2>\n";
        return true;
    }

    IGameSimulation* current = IGameSimulation::getActive();
    if (current && current->getOutcome() == SimulationOutcome::InProgress) {
        std::cout << "Отказ: уже идёт симуляция «" << current->getModeName() << "». Сначала end_simulation.\n";
        return true;
    }

    IGameSimulation* simulation = createSimulation(facade_, mode, players);
    if (simulation) {
        simulation->run();
    }
    return true;
}

NextTurnHandler::NextTurnHandler(std::shared_ptr<StationFacade> facade) : Handler(facade) {
}

bool NextTurnHandler::handle(const std::string& cmd) {
    if (SimulationCommands::firstWord(cmd) != "next_turn") {
        return next_ ? next_->handle(cmd) : false;
    }
    IGameSimulation* simulation = IGameSimulation::getActive();
    if (!simulation) {
        std::cout << "Нет активной симуляции: start_simulation <science|survival> <1|2>\n";
        return true;
    }
    simulation->handleInput("next_turn");   
    return true;
}

EndSimulationHandler::EndSimulationHandler(std::shared_ptr<StationFacade> facade) : Handler(facade) {
}

bool EndSimulationHandler::handle(const std::string& cmd) {
    if (SimulationCommands::firstWord(cmd) != "end_simulation") {
        return next_ ? next_->handle(cmd) : false;
    }
    IGameSimulation* simulation = IGameSimulation::getActive();
    if (!simulation) {
        std::cout << "Нет активной симуляции.\n";
        return true;
    }
    simulation->endSimulation();
    return true;
}

RestartLevelHandler::RestartLevelHandler(std::shared_ptr<StationFacade> facade) : Handler(facade) {
}

bool RestartLevelHandler::handle(const std::string& cmd) {
    if (SimulationCommands::firstWord(cmd) != "restart_level") {
        return next_ ? next_->handle(cmd) : false;
    }
    IGameSimulation* simulation = IGameSimulation::getActive();
    if (!simulation) {
        std::cout << "Нет симуляции для перезапуска.\n";
        return true;
    }
    simulation->restartLevel();
    return true;
}

SimulationInputHandler::SimulationInputHandler(std::shared_ptr<StationFacade> facade) : Handler(facade) {
}

bool SimulationInputHandler::handle(const std::string& cmd) {
    IGameSimulation* simulation = IGameSimulation::getActive();
    if (!simulation || simulation->isExecutingAction()) {
        return next_ ? next_->handle(cmd) : false;
    }
    simulation->handleInput(cmd);
    return true;
}