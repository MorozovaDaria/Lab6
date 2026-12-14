#include "SaveStationCommand.h"
#include "StationMediator.h"
#include "CommandCenter.h"
#include "StationSaver.h"
#include "LoggingProxy.h"

SaveStationCommand::SaveStationCommand(std::shared_ptr<StationMediator> mediator, const std::string& filename)
    : Command(mediator), filename_(filename) {
}

void SaveStationCommand::execute() {
    if (!mediator_) return;
    auto center = mediator_->getCommandCenter();
    if (!center) {
        LoggingProxy::log("SAVE", "CommandCenter недоступен");
        return;
    }

    if (filename_.empty()) {
        LoggingProxy::log("SAVE", "Ошибка: не указано имя файла");
        return;
    }

    if (StationSaver::save(*center, filename_)) {
        LoggingProxy::log("SAVE", "Команда save выполнена успешно");
    }
    else {
        LoggingProxy::log("SAVE", "Команда save завершилась с ошибкой");
    }
}