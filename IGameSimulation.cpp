#include "IGameSimulation.h"

IGameSimulation* IGameSimulation::active_ = nullptr;

IGameSimulation* IGameSimulation::getActive() {
    return active_;
}

bool IGameSimulation::activate(IGameSimulation* simulation) {
    if (active_ && active_ != simulation && active_->getOutcome() == SimulationOutcome::InProgress) {
        return false;   
    }
    active_ = simulation;
    return true;
}

void IGameSimulation::release(IGameSimulation* simulation) {
    if (active_ == simulation) {
        active_ = nullptr;
    }
}