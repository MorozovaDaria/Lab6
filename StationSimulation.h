#pragma once
#include <memory>
#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "IGameSimulation.h"
#include "GameRules.h"
#include "SimulationProgress.h"
#include "State.h"
#include "WaitingForPlayer.h"
#include "ProcessingAction.h"
#include "SimulationOver.h"
#include "StationFacade.h"
#include "StationMediator.h"
#include "CommandCenter.h"
#include "EnvironmentSystem.h"
#include "StationMemento.h"
#include "LoggingProxy.h"

template<class TRules>
class SimulationCore : public IGameSimulation {
    static_assert(std::is_base_of<GameRules, TRules>::value,
        "Параметр TRules должен наследовать GameRules");

private:
    struct ActionGuard {
        bool& flag;
        explicit ActionGuard(bool& f) : flag(f) { flag = true; }
        ~ActionGuard() { flag = false; }
    };

protected:
    std::shared_ptr<StationFacade> facade_;    
    TRules gameRules_;                         
    SimulationProgress progress_;
    SimulationProgress initialProgress_;       
    StationMemento initialSnapshot_;             
    std::unique_ptr<State> currentState_;
    std::vector<std::unique_ptr<State>> retiredStates_;   
    SimulationOutcome outcome_ = SimulationOutcome::NotStarted;
    std::string outcomeReason_;
    bool executingAction_ = false;
    bool started_ = false;
    bool configured_ = false;

    SimulationCore(std::shared_ptr<StationFacade> facade, const TRules& rules, int players)
        : facade_(std::move(facade)), gameRules_(rules), progress_(players), initialProgress_(players) {
        if (!facade_) {
            throw std::invalid_argument("StationSimulation: нужен StationFacade");
        }
    }

    SimulationCore(const SimulationCore&) = delete;
    SimulationCore& operator=(const SimulationCore&) = delete;

    virtual bool advancePlayer() = 0;        
    virtual void printScores() const = 0;    

    std::shared_ptr<StationMediator> mediator() const { return facade_->getMediator(); }
    std::shared_ptr<CommandCenter> center() const { return facade_->getMediator()->getCommandCenter(); }

    void applyLimits() {
        auto station = center();
        if (station->getEnergy() > gameRules_.getMaxEnergy()) {
            station->setEnergy(gameRules_.getMaxEnergy());
            LoggingProxy::log("Rules", "Энергия ограничена правилами: максимум " + std::to_string(gameRules_.getMaxEnergy()));
        }
        if (station->getOxygen() > gameRules_.getMaxOxygen()) {
            station->setOxygen(gameRules_.getMaxOxygen());
            LoggingProxy::log("Rules", "Кислород ограничен правилами: максимум " + std::to_string(gameRules_.getMaxOxygen()));
        }
    }

    void syncEnvironment() {
        auto system = mediator()->getEnvironmentSystem();
        auto environment = center()->getEnvironment();
        if (system && environment) {
            system->changeEnvironment(environment->getName(), gameRules_.getHazardLevel());
        }
    }

    void clearRetired() { retiredStates_.clear(); }

    void runThroughFacade(const std::string& cmd) {
        ActionGuard guard(executingAction_);
        try {
            facade_->processInput(cmd);
        }
        catch (const std::exception& e) {
            LoggingProxy::getInstance().error("Simulation", std::string("Ошибка выполнения команды: ") + e.what());
        }
    }

    void applyConfiguration(const std::shared_ptr<StationFacade>& facade, const TRules& rules) {
        if (!configured_) {
            configured_ = true;
            LoggingProxy::log("Singleton", "Создан единственный экземпляр: " + getModeName());
            return;
        }
        if (facade && facade != facade_) {
            LoggingProxy::getInstance().warning("Singleton",
                "Отказ: сессия привязана к исходной станции, другой фасад не принят");
        }
        if (rules.describe() == gameRules_.describe()) {
            LoggingProxy::log("Singleton", "Возвращён существующий экземпляр: " + getModeName());
            return;
        }
        if (outcome_ == SimulationOutcome::InProgress) {
            LoggingProxy::getInstance().warning("Singleton",
                "Отказ в повторной настройке: идёт игра «" + gameRules_.describe()
                + "». Новые правила «" + rules.describe() + "» не применены. Сначала end_simulation.");
            return;
        }
        gameRules_ = rules;
        currentState_.reset();
        outcome_ = SimulationOutcome::NotStarted;
        started_ = false;
        LoggingProxy::getInstance().warning("Singleton",
            "Правила заменены на «" + rules.describe() + "», сессия сброшена. Для игры нужен run().");
    }

public:
    ~SimulationCore() override {
        IGameSimulation::release(this);
    }

    void run() override {
        if (!IGameSimulation::activate(this)) {
            LoggingProxy::getInstance().warning("Simulation",
                "Отказ: идёт другая симуляция. Сначала end_simulation.");
            return;
        }
        if (started_) {
            LoggingProxy::log("Simulation", "Повторный запуск: прежняя сессия сброшена, станция настраивается заново");
        }
        started_ = true;

        auto station = center();
        progress_ = SimulationProgress(progress_.playerCount());
        gameRules_.setup(*station, progress_);       
        syncEnvironment();
        applyLimits();
        mediator()->resetResearchCount();
        progress_.resetActionPoints(gameRules_.maxActionsPerTurn());
        outcome_ = SimulationOutcome::InProgress;
        outcomeReason_.clear();

        initialSnapshot_ = station->createMemento();
        initialProgress_ = progress_;                 

        std::cout << "\n=== Симуляция: " << getModeName() << " ===\n"
            << "Цель: " << gameRules_.describe() << "\n"
            << "Действий за ход: " << gameRules_.maxActionsPerTurn()
            << ", максимум энергии: " << gameRules_.getMaxEnergy()
            << ", кислорода: " << gameRules_.getMaxOxygen()
            << ", модулей: " << gameRules_.getMaxModules() << "\n";
        LoggingProxy::log("Simulation", "Запуск: " + gameRules_.describe()
            + ", игроков: " + std::to_string(progress_.playerCount()));

        changeState(std::make_unique<WaitingForPlayer>(this));
        clearRetired();
    }

    void changeState(std::unique_ptr<State> newState) override {
        std::string from = currentState_ ? currentState_->getName() : "нет";
        if (currentState_) {
            currentState_->exit();
            retiredStates_.push_back(std::move(currentState_));  
        }
        currentState_ = std::move(newState);
        LoggingProxy::log("State", from + " -> " + currentState_->getName());
        currentState_->enter();
    }

    void nextTurn() override {
        bool roundEnded = advancePlayer();     
        if (roundEnded) {
            auto station = center();
            gameRules_.onRoundEnd(*station, progress_);  
            applyLimits();
            ++progress_.turnNumber;
            if (evaluate() != SimulationOutcome::InProgress) {
                changeState(std::make_unique<SimulationOver>(this));
                return;
            }
            for (int player = 0; player < progress_.playerCount(); ++player) {
                progress_.addScore(player, 1);  
            }
        }
        progress_.resetActionPoints(gameRules_.maxActionsPerTurn());
        changeState(std::make_unique<WaitingForPlayer>(this));
    }

    void handleInput(const std::string& cmd) override {
        if (!currentState_) {
            std::cout << "Симуляция не запущена: start_simulation <science|survival> <1|2>\n";
            return;
        }
        currentState_->handleInput(cmd);
        clearRetired();   
    }

    void executeAction(const std::string& cmd) override {
        auto station = center();
        auto med = mediator();
        const int researchBefore = med->getResearchCount();
        const double energyBefore = station->getEnergy();

        runThroughFacade(cmd);   

        const int researchDone = med->getResearchCount() - researchBefore;
        const int player = progress_.currentPlayer;
        if (researchDone > 0) {
            progress_.researchCompleted += researchDone;
            progress_.addScore(player, 10 * researchDone);
            LoggingProxy::log("Simulation", "Игрок " + std::to_string(player + 1)
                + ": исследование засчитано (+10). Всего исследований: " + std::to_string(progress_.researchCompleted));
        }
        else if (station->getEnergy() < energyBefore) {
            progress_.addScore(player, 2);
        }
        applyLimits();
    }

    void forwardToFacade(const std::string& cmd) override {
        runThroughFacade(cmd);
    }

    SimulationOutcome evaluate() override {
        if (outcome_ != SimulationOutcome::InProgress) return outcome_;
        auto station = center();

        if (gameRules_.checkDefeat(*station, progress_)) {
            outcome_ = SimulationOutcome::Defeat;
            outcomeReason_ = gameRules_.defeatReason(*station, progress_);
        }
        else if (gameRules_.checkVictory(*station, progress_)) {
            outcome_ = SimulationOutcome::Victory;
            outcomeReason_ = "цель достигнута — " + gameRules_.describe();
        }
        return outcome_;
    }

    void printResult() const override {
        auto station = center();
        std::cout << "\n========== ИТОГ: " << getModeName() << " ==========\n"
            << "Результат: " << outcomeToString(outcome_) << "\n";
        if (!outcomeReason_.empty()) {
            std::cout << "Причина: " << outcomeReason_ << "\n";
        }
        std::cout << "Ход: " << progress_.turnNumber
            << " (полностью пройдено: " << progress_.turnNumber - 1 << ")\n"
            << "Исследований: " << progress_.researchCompleted << "\n"
            << "Станция: энергия " << station->getEnergy()
            << ", кислород " << station->getOxygen()
            << ", безопасность " << station->getSafetyLevel()
            << ", модулей " << station->size() << "\n";
        printScores();
        std::cout << "================================================\n";
    }

    void restartLevel() override {
        if (!started_) {
            std::cout << "Уровень ещё не запускался.\n";
            return;
        }
        if (!center()->restore(initialSnapshot_)) {   
            LoggingProxy::getInstance().error("Simulation", "Не удалось восстановить станцию из снимка");
            return;
        }
        progress_ = initialProgress_;
        mediator()->resetResearchCount();
        outcome_ = SimulationOutcome::InProgress;
        outcomeReason_.clear();
        IGameSimulation::activate(this);
        syncEnvironment();
        LoggingProxy::log("Simulation", "Уровень перезапущен из снимка (Memento): " + gameRules_.describe());
        changeState(std::make_unique<WaitingForPlayer>(this));
        clearRetired();
    }

    void endSimulation() override {
        if (outcome_ != SimulationOutcome::InProgress) {
            std::cout << "Симуляция уже завершена.\n";
            return;
        }
        outcome_ = SimulationOutcome::Aborted;
        outcomeReason_ = "симуляция прервана командой end_simulation";
        changeState(std::make_unique<SimulationOver>(this));
        clearRetired();
    }

    State* getCurrentState() const override { return currentState_.get(); }
    int getCurrentPlayer() const override { return progress_.currentPlayer; }
    int getPlayerCount() const override { return progress_.playerCount(); }
    int getTurnNumber() const override { return progress_.turnNumber; }
    int getActionPointsLeft() const override { return progress_.actionPoints; }
    bool spendActionPoint() override { return progress_.spendActionPoint(); }
    SimulationOutcome getOutcome() const override { return outcome_; }
    bool isExecutingAction() const override { return executingAction_; }
    std::string getModeName() const override {
        return gameRules_.getName() + ", игроков: " + std::to_string(progress_.playerCount());
    }
};

template<class TRules, int Players>
class StationSimulation {
    static_assert(Players == 1 || Players == 2, "StationSimulation: поддерживаются только 1 или 2 игрока");
};

template<class TRules>
class StationSimulation<TRules, 1> final : public SimulationCore<TRules> {
private:

    StationSimulation(std::shared_ptr<StationFacade> facade, const TRules& rules)
        : SimulationCore<TRules>(std::move(facade), rules, 1) {
    }

public:
    StationSimulation(const StationSimulation&) = delete;
    StationSimulation& operator=(const StationSimulation&) = delete;
    StationSimulation(StationSimulation&&) = delete;
    StationSimulation& operator=(StationSimulation&&) = delete;

    static StationSimulation& getInstance(std::shared_ptr<StationFacade> facade, const TRules& rules = TRules()) {
        static StationSimulation instance(facade, rules);  
        instance.applyConfiguration(facade, rules);         
        return instance;
    }

protected:

    bool advancePlayer() override {
        this->progress_.currentPlayer = 0;
        return true;
    }

    void printScores() const override {
        std::cout << "Очки игрока: " << this->progress_.getScore(0) << "\n";
    }
};

template<class TRules>
class StationSimulation<TRules, 2> final : public SimulationCore<TRules> {
private:
    StationSimulation(std::shared_ptr<StationFacade> facade, const TRules& rules)
        : SimulationCore<TRules>(std::move(facade), rules, 2) {
    }

public:
    StationSimulation(const StationSimulation&) = delete;
    StationSimulation& operator=(const StationSimulation&) = delete;
    StationSimulation(StationSimulation&&) = delete;
    StationSimulation& operator=(StationSimulation&&) = delete;

    static StationSimulation& getInstance(std::shared_ptr<StationFacade> facade, const TRules& rules = TRules()) {
        static StationSimulation instance(facade, rules);
        instance.applyConfiguration(facade, rules);
        return instance;
    }

protected:

    bool advancePlayer() override {
        this->progress_.currentPlayer = (this->progress_.currentPlayer + 1) % 2;
        return this->progress_.currentPlayer == 0;
    }

    void printScores() const override {
        int first = this->progress_.getScore(0);
        int second = this->progress_.getScore(1);
        std::cout << "Очки: игрок 1 — " << first << ", игрок 2 — " << second << "\n";
        if (first > second)      std::cout << "Лучший результат: игрок 1\n";
        else if (second > first) std::cout << "Лучший результат: игрок 2\n";
        else                     std::cout << "Ничья по очкам\n";
    }
};