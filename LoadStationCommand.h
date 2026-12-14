#pragma once
#include "Command.h"
#include <string>

class LoadStationCommand : public Command {
private:
    std::string filename_;
public:
    LoadStationCommand(std::shared_ptr<StationMediator> mediator, const std::string& filename);
    void execute() override;
};