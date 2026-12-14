#pragma once
#include "State.h"

class SimulationOver : public State {
public:
    explicit SimulationOver(IGameSimulation* simulation);

    void enter() override;
    void exit() override;
    void handleInput(const std::string& cmd) override;
    std::string getName() const override;
};