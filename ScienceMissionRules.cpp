#include "ScienceMissionRules.h"
#include "SimulationProgress.h"
#include "CommandCenter.h"
#include "StandardModuleFactory.h"
#include "AdvancedModuleFactory.h"
#include "EarthOrbit.h"
#include "LoggingProxy.h"
#include <memory>
#include <stdexcept>
#include <string>

namespace {
    const double RESEARCH_COST = 50.0;        
    const double ENERGY_PER_GENERATOR = 40.0; 
}

ScienceMissionRules::ScienceMissionRules(int targetResearch, int turnLimit)
    : targetResearch_(targetResearch), turnLimit_(turnLimit) {
    if (targetResearch_ < 1 || turnLimit_ < 1) {
        throw std::invalid_argument("ScienceMissionRules: параметры должны быть больше нуля");
    }
}

std::string ScienceMissionRules::getName() const {
    return "Научная миссия";
}

std::string ScienceMissionRules::describe() const {
    return "Научная миссия (исследований: " + std::to_string(targetResearch_)
        + ", лимит ходов: " + std::to_string(turnLimit_) + ")";
}

void ScienceMissionRules::setup(CommandCenter& station, SimulationProgress& /*progress*/) const {
    station.clearModules();
    station.setMaxModules(getMaxModules());
    station.setEnergy(2000.0);           
    station.setOxygen(300.0);
    station.setSafetyLevel(100);
    station.setEnvironment(std::make_shared<EarthOrbit>());

    StandardModuleFactory standard;
    AdvancedModuleFactory advanced;
    station.addModule(standard.createModule("biology", "Биолаборатория"));
    station.addModule(advanced.createModule("physics", "Физическая лаборатория"));
    station.addModule(standard.createModule("solar", "Солнечная панель"));

    for (size_t i = 0; i < station.size(); ++i) {
        station.getModuleByIndex(i)->activate();
    }
    LoggingProxy::log("Rules", "Научная миссия: 2 лаборатории и панель включены, энергия 2000, орбита Земли");
}

bool ScienceMissionRules::checkVictory(const CommandCenter& /*station*/, const SimulationProgress& progress) const {
    return progress.researchCompleted >= targetResearch_;
}

bool ScienceMissionRules::checkDefeat(const CommandCenter& station, const SimulationProgress& progress) const {
    if (checkVictory(station, progress)) return false;
    return progress.turnNumber > turnLimit_ || station.getEnergy() < RESEARCH_COST;
}

std::string ScienceMissionRules::defeatReason(const CommandCenter& station, const SimulationProgress& progress) const {
    if (progress.turnNumber > turnLimit_) {
        return "время миссии вышло: " + std::to_string(turnLimit_) + " ходов, выполнено исследований "
            + std::to_string(progress.researchCompleted) + " из " + std::to_string(targetResearch_);
    }
    if (station.getEnergy() < RESEARCH_COST) {
        return "энергии не хватает даже на одно исследование";
    }
    return "условие поражения выполнено";
}

void ScienceMissionRules::onRoundEnd(CommandCenter& station, SimulationProgress& /*progress*/) const {
    int generators = 0;
    for (size_t i = 0; i < station.size(); ++i) {
        Module* module = station.getModuleByIndex(i);
        if (module && module->getIsActive()
            && (module->getType() == "SolarModule" || module->getType() == "ReactorModule")) {
            ++generators;
        }
    }
    if (generators > 0) {
        double gain = ENERGY_PER_GENERATOR * generators;
        station.restoreEnergy(gain);
        LoggingProxy::log("Rules", "Конец хода: генераторы выработали " + std::to_string(gain) + " энергии");
    }
}

double ScienceMissionRules::getMaxEnergy() const { return 2500.0; }
double ScienceMissionRules::getMaxOxygen() const { return 300.0; }
std::size_t ScienceMissionRules::getMaxModules() const { return 6; }
int ScienceMissionRules::maxActionsPerTurn() const { return 2; }
int ScienceMissionRules::getTurnLimit() const { return turnLimit_; }
int ScienceMissionRules::getHazardLevel() const { return 10; }