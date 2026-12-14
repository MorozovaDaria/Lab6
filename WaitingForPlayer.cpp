#include "WaitingForPlayer.h"
#include "ProcessingAction.h"
#include "IGameSimulation.h"
#include <iostream>
#include <memory>

WaitingForPlayer::WaitingForPlayer(IGameSimulation* simulation) : State(simulation) {
}

void WaitingForPlayer::enter() {
    std::cout << "\n--- Ход " << simulation_->getTurnNumber()
        << " | игрок " << (simulation_->getCurrentPlayer() + 1) << " из " << simulation_->getPlayerCount()
        << " | осталось действий: " << simulation_->getActionPointsLeft() << " ---\n";
}

void WaitingForPlayer::exit() {
}

void WaitingForPlayer::handleInput(const std::string& cmd) {
    std::string word = SimulationCommands::firstWord(cmd);

    if (SimulationCommands::isInfo(word)) {
        simulation_->forwardToFacade(cmd);
        return;
    }

    if (SimulationCommands::isGameAction(word)) {
        simulation_->changeState(std::make_unique<ProcessingAction>(simulation_));
        simulation_->getCurrentState()->handleInput(cmd);
        return;
    }

    std::cout << "Команда '" << cmd << "' недоступна во время хода.\n"
        << "Действия: build, activate, deactivate, move, repair, energy, research, next_turn. Справка: help\n";
}

std::string WaitingForPlayer::getName() const {
    return "WaitingForPlayer";
}