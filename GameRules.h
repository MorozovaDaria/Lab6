#pragma once
#include <string>
#include <cstddef>

class CommandCenter;
struct SimulationProgress;

class GameRules {
public:
    virtual ~GameRules() = default;

    virtual std::string getName() const = 0;     
    virtual std::string describe() const = 0;   

    virtual void setup(CommandCenter& station, SimulationProgress& progress) const = 0;

    virtual bool checkVictory(const CommandCenter& station, const SimulationProgress& progress) const = 0;
    virtual bool checkDefeat(const CommandCenter& station, const SimulationProgress& progress) const = 0;
    virtual std::string defeatReason(const CommandCenter& station, const SimulationProgress& progress) const = 0;

    virtual void onRoundEnd(CommandCenter& station, SimulationProgress& progress) const = 0;

    virtual double getMaxEnergy() const = 0;
    virtual double getMaxOxygen() const = 0;
    virtual std::size_t getMaxModules() const = 0;
    virtual int maxActionsPerTurn() const = 0;
    virtual int getTurnLimit() const = 0;
    virtual int getHazardLevel() const = 0;      
};