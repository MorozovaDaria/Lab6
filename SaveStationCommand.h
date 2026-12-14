#pragma once
#include "Command.h"
#include <string>

class SaveStationCommand : public Command {
private:
    std::string filename_;
public:
    SaveStationCommand(std::shared_ptr<StationMediator> mediator, const std::string& filename);
    void execute() override;
};