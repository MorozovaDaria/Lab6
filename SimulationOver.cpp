#include "SimulationOver.h"
#include "IGameSimulation.h"
#include <iostream>

SimulationOver::SimulationOver(IGameSimulation* simulation) : State(simulation) {
}

void SimulationOver::enter() {
    simulation_->printResult();
}

void SimulationOver::exit() {
}

void SimulationOver::handleInput(const std::string& cmd) {
    if (SimulationCommands::isInfo(SimulationCommands::firstWord(cmd))) {
        simulation_->forwardToFacade(cmd);
        return;
    }
    std::cout << "—имул€ци€ завершена Ч действие '" << cmd << "' не прин€то.\n"
        << "ƒоступно: restart_level, start_simulation <science|survival> <1|2>, status, help\n";
}

std::string SimulationOver::getName() const {
    return "SimulationOver";
}