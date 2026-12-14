#pragma once
#include "State.h"

class WaitingForPlayer : public State {
public:
    explicit WaitingForPlayer(IGameSimulation* simulation);

    void enter() override;
    void exit() override;
    void handleInput(const std::string& cmd) override;
    std::string getName() const override;
};