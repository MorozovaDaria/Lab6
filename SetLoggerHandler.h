#pragma once
#include "Handler.h"

class SetLoggerHandler : public Handler {
public:
    SetLoggerHandler(std::shared_ptr<StationFacade> facade);
    bool handle(const std::string& cmd) override;
};
