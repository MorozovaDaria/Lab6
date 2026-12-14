#include "LoadStationCommand.h"
#include "StationMediator.h"
#include "CommandCenter.h"
#include "StationLoader.h"
#include "EnvironmentSystem.h"
#include "LoggingProxy.h"

LoadStationCommand::LoadStationCommand(std::shared_ptr<StationMediator> mediator, const std::string& filename)
    : Command(mediator), filename_(filename) {
}

void LoadStationCommand::execute() {
    if (!mediator_) return;
    auto center = mediator_->getCommandCenter();
    if (!center) {
        LoggingProxy::log("LOAD", "CommandCenter недоступен");
        return;
    }

    if (filename_.empty()) {
        LoggingProxy::log("LOAD", "Ошибка: не указано имя файла");
        return;
    }

    StationMemento memento = StationLoader::load(filename_);
    if (memento.getState().maxModules == 0 && memento.getModules().empty()) {
        LoggingProxy::log("LOAD", "Загрузка отменена — файл невалиден или повреждён");
        return;
    }

    if (center->restore(memento)) {
        auto envSys = mediator_->getEnvironmentSystem();
        if (envSys) {
            envSys->changeEnvironment(memento.getEnvironment().type, memento.getEnvironment().hazardLevel);
        }
        LoggingProxy::log("LOAD", "Состояние успешно восстановлено из " + filename_);
    }
    else {
        LoggingProxy::log("LOAD", "Не удалось восстановить состояние");
    }
}