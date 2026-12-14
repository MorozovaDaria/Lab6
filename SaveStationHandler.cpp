#include "SaveStationHandler.h"
#include "StationFacade.h"
#include "SaveStationCommand.h"
#include <sstream>
#include <iostream>

SaveStationHandler::SaveStationHandler(std::shared_ptr<StationFacade> facade)
    : Handler(facade) {
}

bool SaveStationHandler::handle(const std::string& cmd) {
    std::istringstream iss(cmd);
    std::string action, filename;

    if (!(iss >> action) || action != "save") {
        return next_ ? next_->handle(cmd) : false;
    }

    if (!(iss >> filename) || filename.empty()) {
        std::cout << "Ошибка: команда save требует имя файла. Пример: save station1.sav\n";
        return true; 
    }

    auto command = std::make_shared<SaveStationCommand>(facade_->getMediator(), filename);
    facade_->executeCommand(command);
    return true;
}