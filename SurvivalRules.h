#pragma once
#include "GameRules.h"

class SurvivalRules : public GameRules {
private:
    int turnsToSurvive_;

public:
    explicit SurvivalRules(int turnsToSurvive = 15);

    std::string getName() const override;
    std::string describe() const override;

    void setup(CommandCenter& station, SimulationProgress& progress) const override;
    bool checkVictory(const CommandCenter& station, const SimulationProgress& progress) const override;
    bool checkDefeat(const CommandCenter& station, const SimulationProgress& progress) const override;
    std::string defeatReason(const CommandCenter& station, const SimulationProgress& progress) const override;
    void onRoundEnd(CommandCenter& station, SimulationProgress& progress) const override;

    double getMaxEnergy() const override;
    double getMaxOxygen() const override;
    std::size_t getMaxModules() const override;
    int maxActionsPerTurn() const override;
    int getTurnLimit() const override;
    int getHazardLevel() const override;
};