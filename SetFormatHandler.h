#pragma once
#include "Handler.h"

class SetFormatHandler : public Handler {
public:
    SetFormatHandler(std::shared_ptr<StationFacade> facade);
    bool handle(const std::string& cmd) override;
};
