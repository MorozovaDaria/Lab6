#pragma once
#include "Handler.h"

class LoadStationHandler : public Handler {
public:
    LoadStationHandler(std::shared_ptr<StationFacade> facade);
    bool handle(const std::string& cmd) override;
};