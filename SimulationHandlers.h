#pragma once
#include "Handler.h"

class StartSimulationHandler : public Handler {
public:
    StartSimulationHandler(std::shared_ptr<StationFacade> facade);
    bool handle(const std::string& cmd) override;
};

class NextTurnHandler : public Handler {
public:
    NextTurnHandler(std::shared_ptr<StationFacade> facade);
    bool handle(const std::string& cmd) override;
};

class EndSimulationHandler : public Handler {
public:
    EndSimulationHandler(std::shared_ptr<StationFacade> facade);
    bool handle(const std::string& cmd) override;
};

class RestartLevelHandler : public Handler {
public:
    RestartLevelHandler(std::shared_ptr<StationFacade> facade);
    bool handle(const std::string& cmd) override;
};

class SimulationInputHandler : public Handler {
public:
    SimulationInputHandler(std::shared_ptr<StationFacade> facade);
    bool handle(const std::string& cmd) override;
};