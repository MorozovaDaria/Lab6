#pragma once
#include "State.h"

class ProcessingAction : public State {
public:
    explicit ProcessingAction(IGameSimulation* simulation);

    void enter() override;
    void exit() override;
    void handleInput(const std::string& cmd) override;
    std::string getName() const override;
};