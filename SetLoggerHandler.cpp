#include "SetLoggerHandler.h"
#include "StationFacade.h"
#include <sstream>

SetLoggerHandler::SetLoggerHandler(std::shared_ptr<StationFacade> facade)
    : Handler(facade)
{
}

bool SetLoggerHandler::handle(const std::string& cmd) {
    std::istringstream iss(cmd);
    std::string action, type, filename;

    if (!(iss >> action) || action != "set_logger") {
        return next_ ? next_->handle(cmd) : false;
    }

    if (!(iss >> type)) {
        return true; 
    }

    if (type == "file") {
        iss >> filename;
        if (facade_->getLogger()) {
            facade_->getLogger()->setLoggerFromString("file", filename.empty() ? "station.log" : filename);
        }
    }
    else {
        if (facade_->getLogger()) {
            facade_->getLogger()->setLoggerFromString(type);
        }
    }

    return true;
}