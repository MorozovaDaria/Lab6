#include "LoadStationHandler.h"
#include "StationFacade.h"
#include "LoadStationCommand.h"
#include <sstream>
#include <iostream>

LoadStationHandler::LoadStationHandler(std::shared_ptr<StationFacade> facade)
    : Handler(facade) {
}

bool LoadStationHandler::handle(const std::string& cmd) {
    std::istringstream iss(cmd);
    std::string action, filename;

    if (!(iss >> action) || action != "load") {
        return next_ ? next_->handle(cmd) : false;
    }

    if (!(iss >> filename) || filename.empty()) {
        std::cout << "Ошибка: команда load требует имя файла. Пример: load station1.sav\n";
        return true;
    }

    auto command = std::make_shared<LoadStationCommand>(facade_->getMediator(), filename);
    facade_->executeCommand(command);
    return true;
}