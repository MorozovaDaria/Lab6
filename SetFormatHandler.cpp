#include "SetFormatHandler.h"
#include "StationFacade.h"
#include <sstream>

SetFormatHandler::SetFormatHandler(std::shared_ptr<StationFacade> facade)
    : Handler(facade)
{
}

bool SetFormatHandler::handle(const std::string& cmd) {
    std::istringstream iss(cmd);
    std::string action, type;

    if (!(iss >> action) || action != "set_format") {
        return next_ ? next_->handle(cmd) : false;
    }

    if (iss >> type) {
        if (facade_->getLogger()) {
            facade_->getLogger()->setFormatterFromString(type);
        }
    }

    return true;
}