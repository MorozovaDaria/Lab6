#include "ProcessingAction.h"
#include "WaitingForPlayer.h"
#include "SimulationOver.h"
#include "IGameSimulation.h"
#include "LoggingProxy.h"
#include <memory>
#include <string>

ProcessingAction::ProcessingAction(IGameSimulation* simulation) : State(simulation) {
}

void ProcessingAction::enter() {
}

void ProcessingAction::exit() {
}

void ProcessingAction::handleInput(const std::string& cmd) {
    const std::string player = std::to_string(simulation_->getCurrentPlayer() + 1);

    if (SimulationCommands::firstWord(cmd) == "next_turn") {
        LoggingProxy::log("Simulation", "Игрок " + player + " завершает ход");
        simulation_->nextTurn();
        return;
    }

    LoggingProxy::log("Simulation", "Игрок " + player + " выполняет: " + cmd);
    simulation_->executeAction(cmd);

    if (simulation_->evaluate() != SimulationOutcome::InProgress) {
        simulation_->changeState(std::make_unique<SimulationOver>(simulation_));
        return;
    }

    if (simulation_->spendActionPoint()) {
        simulation_->changeState(std::make_unique<WaitingForPlayer>(simulation_));
    }
    else {
        simulation_->nextTurn();
    }
}

std::string ProcessingAction::getName() const {
    return "ProcessingAction";
}