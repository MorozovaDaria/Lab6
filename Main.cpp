#include <iostream>
#include <memory>
#include <string>
#include <fstream>
#include <windows.h>

#include "CommandCenter.h"
#include "EnergySystem.h"
#include "EnvironmentSystem.h"
#include "StationMediator.h"
#include "StationFacade.h"
#include "LoggingProxy.h"

#include "ActivateHandler.h"
#include "DeactivateHandler.h"
#include "MoveHandler.h"
#include "RepairHandler.h"
#include "EnergyHandler.h"
#include "ResearchHandler.h"
#include "BuildHandler.h"
#include "StatusHandler.h"
#include "HelpHandler.h"
#include "ExitHandler.h"
#include "SetLoggerHandler.h"
#include "SetFormatHandler.h"
#include "SaveStationHandler.h"
#include "LoadStationHandler.h"
#include "SimulationHandlers.h"
#include "StationSimulation.h"
#include "ScienceMissionRules.h"
#include "SurvivalRules.h"
#include "SimulationProgress.h"

void printSeparator(const std::string& title) {
    std::cout << "\n========== " << title << " ==========\n";
}

void damageFile(const std::string& filename) {
    std::fstream file(filename, std::ios::in | std::ios::out | std::ios::binary);
    if (!file.is_open()) {
        std::cout << "[TEST] Не удалось открыть файл для повреждения: " << filename << "\n";
        return;
    }

    file.seekp(40);
    char bad = 'X';
    file.write(&bad, 1);
    file.close();
    std::cout << "[TEST] Файл " << filename << " намеренно повреждён (изменён 1 байт)\n";
}

void step(const std::shared_ptr<StationFacade>& facade, const std::string& cmd) {
    std::cout << "\n> " << cmd << "\n";
    facade->processInput(cmd);
}

void waitForEnter() {
    std::cout << "\n[Нажмите Enter, чтобы продолжить]";
    std::string dummy;
    std::getline(std::cin, dummy);
}

// ===================== Сценарии работы 5 =====================
void runLab5Scenarios(const std::shared_ptr<StationFacade>& facade) {
    printSeparator("СЦЕНАРИЙ 1: Сохранение текущего состояния");

    facade->processInput("set_logger console");
    facade->processInput("set_format text");

    facade->processInput("build solar \"Солнечная панель-1\"");
    facade->processInput("build biology \"Биолаборатория-1\"");
    facade->processInput("activate 0");
    facade->processInput("activate 1");
    facade->processInput("energy 0 10");
    facade->processInput("status");

    facade->processInput("save station1.sav");
    std::cout << ">>> Состояние сохранено в station1.sav\n";

    printSeparator("СЦЕНАРИЙ 2: Загрузка сохранённого состояния");

    std::cout << ">>> Сейчас изменим состояние станции (добавим ещё модуль)...\n";
    facade->processInput("build crew \"Жилой отсек\"");
    facade->processInput("status");

    std::cout << ">>> Загружаем station1.sav (состояние должно откатиться)...\n";
    facade->processInput("load station1.sav");
    facade->processInput("status");
    std::cout << ">>> Проверьте: должно быть 2 модуля (как в момент сохранения)\n";

    printSeparator("СЦЕНАРИЙ 3: Загрузка повреждённого файла");

    std::cout << ">>> Создаём копию файла и повреждаем её...\n";
    {
        std::ifstream src("station1.sav", std::ios::binary);
        std::ofstream dst("station1_damaged.sav", std::ios::binary);
        if (src && dst) {
            dst << src.rdbuf();
        }
    }
    damageFile("station1_damaged.sav");

    std::cout << ">>> Пытаемся загрузить повреждённый файл...\n";
    facade->processInput("load station1_damaged.sav");
    std::cout << ">>> Ожидается сообщение об ошибке валидации. Текущее состояние станции НЕ должно измениться.\n";
    facade->processInput("status");

    printSeparator("СЦЕНАРИЙ 4: Сохранение во время активной работы");

    facade->processInput("repair 0");
    facade->processInput("research 1");
    facade->processInput("status");

    std::cout << ">>> Сохраняем промежуточное состояние...\n";
    facade->processInput("save mid.sav");

    std::cout << ">>> Продолжаем работу (ещё один модуль)...\n";
    facade->processInput("build medical \"Медблок\"");
    facade->processInput("activate 2");
    facade->processInput("status");

    std::cout << ">>> Загружаем mid.sav (состояние должно вернуться к моменту сохранения)...\n";
    facade->processInput("load mid.sav");
    facade->processInput("status");
    std::cout << ">>> Проверьте: модуль \"Медблок\" должен исчезнуть, состояние — как в mid.sav\n";
}

// ===================== Сценарии работы 6 =====================
void runLab6Scenarios(const std::shared_ptr<StationFacade>& facade) {
    facade->processInput("set_logger console");
    facade->processInput("set_format text");

    // ---------- 1. Научная миссия, один игрок ----------
    printSeparator("СЦЕНАРИЙ 1: «Научная миссия», 1 игрок");
    std::cout << ">>> 2 действия за ход, цель — 3 исследования. После победы ввод не принимается.\n";
    step(facade, "start_simulation science 1");
    step(facade, "status");      
    step(facade, "research 0");    
    step(facade, "research 1");   
    step(facade, "research 0");   
    step(facade, "research 1");    
    waitForEnter();

    // ---------- 2. Научная миссия, два игрока ----------
    printSeparator("СЦЕНАРИЙ 2: «Научная миссия», 2 игрока");
    std::cout << ">>> Ходы по очереди, очки у каждого игрока свои.\n";
    step(facade, "start_simulation science 2");
    step(facade, "research 0");    
    step(facade, "research 1");   
    step(facade, "repair 2");     
    step(facade, "research 0");   
    waitForEnter();

    // ---------- 3. Выживание: 15 ходов с авариями, затем поражение без кислорода ----------
    printSeparator("СЦЕНАРИЙ 3а: «Выживание», 1 игрок — продержаться 15 ходов");
    std::cout << ">>> Каждый 3-й ход авария. На 4-м ходу чиним панель, остальное время пропускаем ход.\n";
    step(facade, "start_simulation survival 1");
    for (int i = 0; i < 3; ++i) step(facade, "next_turn");    
    step(facade, "repair 0");                                 
    for (int i = 0; i < 11; ++i) step(facade, "next_turn");   
    waitForEnter();

    printSeparator("СЦЕНАРИЙ 3б: «Выживание» — потеря кислорода");
    std::cout << ">>> Уровень заново из снимка (Memento), выключаем жизнеобеспечение: кислорода хватит на 8 ходов.\n";
    step(facade, "restart_level");
    step(facade, "deactivate 1");                             
    for (int i = 0; i < 7; ++i) step(facade, "next_turn");  
    waitForEnter();

    // ---------- 4. Завершение симуляции ----------
    printSeparator("СЦЕНАРИЙ 4: Завершение симуляции командой end_simulation");
    step(facade, "start_simulation science 2");
    step(facade, "research 0");        
    step(facade, "end_simulation");    
    step(facade, "research 1");        
    waitForEnter();

    // ---------- 5. Синглтон, политика повторной настройки, присваивание ----------
    printSeparator("СЦЕНАРИЙ 5: Синглтон и повторная настройка");
    auto& first = StationSimulation<ScienceMissionRules, 1>::getInstance(facade);
    auto& second = StationSimulation<ScienceMissionRules, 1>::getInstance(facade);
    std::cout << ">>> Первый getInstance: " << &first << ", второй: " << &second
        << ((&first == &second) ? " — один и тот же объект\n" : " — ОШИБКА: разные объекты\n");

    std::cout << "\n>>> Другие правила, игра не идёт: сессия явно сбрасывается и запускается с новыми правилами\n";
    StationSimulation<ScienceMissionRules, 1>::getInstance(facade, ScienceMissionRules(5, 10)).run();

    std::cout << "\n>>> Снова правила по умолчанию, но игра идёт: отказ, правила не меняются\n";
    StationSimulation<ScienceMissionRules, 1>::getInstance(facade);

    std::cout << "\n>>> Другая симуляция поверх идущей: отказ\n";
    step(facade, "start_simulation survival 1");
    step(facade, "end_simulation");

    std::cout << "\n>>> Присваивание объекта и ссылка — разные вещи\n";
    SimulationProgress original(2);
    original.addScore(0, 5);
    SimulationProgress copy = original;    
    SimulationProgress& alias = original;   
    copy.addScore(0, 100);
    alias.addScore(1, 7);
    std::cout << "original: " << original.getScore(0) << " / " << original.getScore(1)
        << " (изменился через ссылку, копия на него не повлияла)\n";
    std::cout << "copy:     " << copy.getScore(0) << " / " << copy.getScore(1) << "\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "RU");

    auto center = std::make_shared<CommandCenter>(20);
    auto energySys = std::make_shared<EnergySystem>(1000.0);
    auto envSys = std::make_shared<EnvironmentSystem>();

    auto mediator = std::make_shared<StationMediator>();
    mediator->setCommandCenter(center);
    mediator->setEnergySystem(energySys);
    mediator->setEnvironmentSystem(envSys);
    center->setMediator(mediator);

    auto logger = std::make_shared<LoggingProxy>();
    LoggingProxy::setInstance(logger.get());

    auto facade = std::make_shared<StationFacade>(mediator, logger);

    auto startSimulationHandler = std::make_shared<StartSimulationHandler>(facade);
    auto nextTurnHandler = std::make_shared<NextTurnHandler>(facade);
    auto endSimulationHandler = std::make_shared<EndSimulationHandler>(facade);
    auto restartLevelHandler = std::make_shared<RestartLevelHandler>(facade);
    auto simulationInputHandler = std::make_shared<SimulationInputHandler>(facade);

    auto activateHandler = std::make_shared<ActivateHandler>(facade);
    auto deactivateHandler = std::make_shared<DeactivateHandler>(facade);
    auto moveHandler = std::make_shared<MoveHandler>(facade);
    auto repairHandler = std::make_shared<RepairHandler>(facade);
    auto energyHandler = std::make_shared<EnergyHandler>(facade);
    auto researchHandler = std::make_shared<ResearchHandler>(facade);
    auto buildHandler = std::make_shared<BuildHandler>(facade);
    auto statusHandler = std::make_shared<StatusHandler>(facade);
    auto saveHandler = std::make_shared<SaveStationHandler>(facade);
    auto loadHandler = std::make_shared<LoadStationHandler>(facade);
    auto setLoggerHandler = std::make_shared<SetLoggerHandler>(facade);
    auto setFormatHandler = std::make_shared<SetFormatHandler>(facade);
    auto helpHandler = std::make_shared<HelpHandler>(facade);
    auto exitHandler = std::make_shared<ExitHandler>(facade);

    startSimulationHandler->setNext(nextTurnHandler);
    nextTurnHandler->setNext(endSimulationHandler);
    endSimulationHandler->setNext(restartLevelHandler);
    restartLevelHandler->setNext(simulationInputHandler);
    simulationInputHandler->setNext(activateHandler);

    activateHandler->setNext(deactivateHandler);
    deactivateHandler->setNext(moveHandler);
    moveHandler->setNext(repairHandler);
    repairHandler->setNext(energyHandler);
    energyHandler->setNext(researchHandler);
    researchHandler->setNext(buildHandler);
    buildHandler->setNext(statusHandler);
    statusHandler->setNext(saveHandler);
    saveHandler->setNext(loadHandler);
    loadHandler->setNext(setLoggerHandler);
    setLoggerHandler->setNext(setFormatHandler);
    setFormatHandler->setNext(helpHandler);
    helpHandler->setNext(exitHandler);

    facade->setHandlerChain(startSimulationHandler);

    std::cout << "=== Система управления станцией (Лабораторная 6 — симуляция с правилами) ===\n";
    std::cout << "1 — сценарии работы 5 (сохранение и загрузка), затем сценарии работы 6\n";
    std::cout << "2 — только сценарии работы 6 (симуляция)\n";
    std::cout << "3 — сразу интерактивный режим\n";
    std::cout << "Выбор: ";
    std::string choice;
    std::getline(std::cin, choice);

    if (choice == "1") {
        runLab5Scenarios(facade);
        waitForEnter();
        runLab6Scenarios(facade);
    }
    else if (choice == "2") {
        runLab6Scenarios(facade);
    }

    printSeparator("Интерактивный режим");
    std::cout << "Симуляция: start_simulation <science|survival> <1|2>, next_turn, end_simulation, restart_level\n";
    std::cout << "Станция: build, activate, deactivate, move, repair, energy, research, status,\n";
    std::cout << "save <file>, load <file>, set_logger, set_format, help, exit\n\n";

    std::string input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);

        if (input == "exit") {
            break;
        }
        if (!input.empty()) {
            facade->processInput(input);
        }
    }

    std::cout << "\nЗавершение работы программы.\n";
    return 0;
}