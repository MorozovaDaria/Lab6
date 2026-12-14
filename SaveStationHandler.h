#pragma once
#include "Handler.h"

class SaveStationHandler : public Handler {
public:
    SaveStationHandler(std::shared_ptr<StationFacade> facade);
    bool handle(const std::string& cmd) override;
};