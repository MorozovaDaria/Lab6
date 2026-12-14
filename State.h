#pragma once
#include <string>

class IGameSimulation;

class State {
protected:
    IGameSimulation* simulation_;   

public:
    explicit State(IGameSimulation* simulation) : simulation_(simulation) {}
    virtual ~State() = default;

    virtual void enter() = 0;                             
    virtual void exit() = 0;                                 
    virtual void handleInput(const std::string& cmd) = 0;   
    virtual std::string getName() const = 0;                
};

namespace SimulationCommands {
    std::string firstWord(const std::string& cmd);
    bool isGameAction(const std::string& word);   
    bool isInfo(const std::string& word);        
}