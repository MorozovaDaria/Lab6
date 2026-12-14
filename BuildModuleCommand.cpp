#include "BuildModuleCommand.h"
#include "StationMediator.h"
#include "CommandCenter.h"
#include "StandardModuleFactory.h"
#include "AdvancedModuleFactory.h"
#include "LoggingProxy.h"
#include <memory>
#include <string>
#include <algorithm>

BuildModuleCommand::BuildModuleCommand(std::shared_ptr<StationMediator> mediator,
    const std::string& type,
    const std::string& name)
    : Command(mediator), type_(type), name_(name) {
}

void BuildModuleCommand::execute() {
    if (!mediator_) return;

    auto center = mediator_->getCommandCenter();
    if (!center) {
        LoggingProxy::log("Command", "CommandCenter недоступен");
        return;
    }

    std::string type = type_;
    std::transform(type.begin(), type.end(), type.begin(), ::tolower);

    std::unique_ptr<Module> module;

    if (type == "solar" || type == "energy" ||
        type == "crew" || type == "apartment" ||
        type == "biology" || type == "research") {

        StandardModuleFactory factory;
        module = factory.createModule(type, name_);
    }
    else if (type == "medical" || type == "reactor" || type == "physics") {
        AdvancedModuleFactory factory;
        module = factory.createModule(type, name_);
    }
    else {
        LoggingProxy::log("Command", "Неизвестный тип модуля: " + type_);
        return;
    }

    if (!module) {
        LoggingProxy::log("Command", "Фабрика вернула nullptr для типа: " + type_);
        return;
    }

    if (!center->addModule(std::move(module))) {
        LoggingProxy::log("Command", "Не удалось добавить модуль (возможно, достигнут лимит)");
        return;
    }

    LoggingProxy::log("Command", "Модуль [" + name_ + "] успешно построен и добавлен на станцию.");
}