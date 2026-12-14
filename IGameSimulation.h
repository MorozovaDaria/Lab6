#pragma once
#include <memory>
#include <string>

class State;

enum class SimulationOutcome {
    NotStarted,   
    InProgress,   
    Victory,
    Defeat,
    Aborted       
};

inline std::string outcomeToString(SimulationOutcome outcome) {
    switch (outcome) {
    case SimulationOutcome::NotStarted: return "ÌÂ Á‡ÔÛ˘ÂÌ‡";
    case SimulationOutcome::InProgress: return "Ë‰∏Ú";
    case SimulationOutcome::Victory:    return "œŒ¡≈ƒ¿";
    case SimulationOutcome::Defeat:     return "œŒ–¿∆≈Õ»≈";
    case SimulationOutcome::Aborted:    return "œ–≈–¬¿Õ¿";
    }
    return "?";
}

class IGameSimulation {
private:
    static IGameSimulation* active_;   

public:
    virtual ~IGameSimulation() = default;

    virtual void run() = 0;
    virtual void changeState(std::unique_ptr<State> newState) = 0;
    virtual void nextTurn() = 0;
    virtual int getCurrentPlayer() const = 0;

    virtual void handleInput(const std::string& cmd) = 0;
    virtual State* getCurrentState() const = 0;

    virtual int getPlayerCount() const = 0;
    virtual int getTurnNumber() const = 0;
    virtual int getActionPointsLeft() const = 0;
    virtual bool spendActionPoint() = 0;                       
    virtual void executeAction(const std::string& cmd) = 0;     
    virtual void forwardToFacade(const std::string& cmd) = 0;    
    virtual SimulationOutcome evaluate() = 0;                    
    virtual SimulationOutcome getOutcome() const = 0;
    virtual void printResult() const = 0;

    virtual void restartLevel() = 0;     
    virtual void endSimulation() = 0;
    virtual bool isExecutingAction() const = 0;
    virtual std::string getModeName() const = 0;

    static IGameSimulation* getActive();

protected:
    static bool activate(IGameSimulation* simulation);
    static void release(IGameSimulation* simulation);
};