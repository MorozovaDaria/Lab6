#include "SurvivalRules.h"
#include "SimulationProgress.h"
#include "CommandCenter.h"
#include "StandardModuleFactory.h"
#include "AsteroidField.h"
#include "LoggingProxy.h"
#include <memory>
#include <stdexcept>
#include <string>
#include <algorithm>

namespace {
    const double OXYGEN_USE_PER_TURN = 15.0;    
    const double OXYGEN_PER_LIFE_SUPPORT = 10.0; 
    const int METEOR_EVERY = 3;                  
    const int METEOR_DAMAGE = 40;                

    bool isLifeSupport(const std::string& type) {
        return type == "CrewCabin" || type == "MedicalCabin";
    }
}

SurvivalRules::SurvivalRules(int turnsToSurvive) : turnsToSurvive_(turnsToSurvive) {
    if (turnsToSurvive_ < 1) {
        throw std::invalid_argument("SurvivalRules: число ходов должно быть больше нуля");
    }
}

std::string SurvivalRules::getName() const {
    return "Выживание";
}

std::string SurvivalRules::describe() const {
    return "Выживание (продержаться ходов: " + std::to_string(turnsToSurvive_) + ")";
}

void SurvivalRules::setup(CommandCenter& station, SimulationProgress& /*progress*/) const {
    station.clearModules();
    station.setMaxModules(getMaxModules());
    station.setEnergy(600.0);
    station.setOxygen(120.0);            
    station.setSafetyLevel(100);
    station.setEnvironment(std::make_shared<AsteroidField>());  

    StandardModuleFactory standard;
    station.addModule(standard.createModule("solar", "Солнечная панель"));
    station.addModule(standard.createModule("crew", "Система жизнеобеспечения"));

    for (size_t i = 0; i < station.size(); ++i) {
        station.getModuleByIndex(i)->activate();
    }
    LoggingProxy::log("Rules", "Выживание: панель и жизнеобеспечение включены, кислород 120, астероидное поле");
}

bool SurvivalRules::checkVictory(const CommandCenter& /*station*/, const SimulationProgress& progress) const {
 
    return progress.turnNumber > turnsToSurvive_;
}

bool SurvivalRules::checkDefeat(const CommandCenter& station, const SimulationProgress& /*progress*/) const {
    return station.getOxygen() <= 0.0 || station.getSafetyLevel() <= 0 || station.size() == 0;
}

std::string SurvivalRules::defeatReason(const CommandCenter& station, const SimulationProgress& /*progress*/) const {
    if (station.getOxygen() <= 0.0) return "кислород закончился";
    if (station.getSafetyLevel() <= 0) return "целостность станции упала до нуля";
    if (station.size() == 0) return "все модули разрушены";
    return "условие поражения выполнено";
}

void SurvivalRules::onRoundEnd(CommandCenter& station, SimulationProgress& progress) const {

    int lifeSupport = 0;
    for (size_t i = 0; i < station.size(); ++i) {
        Module* module = station.getModuleByIndex(i);
        if (module && module->getIsActive() && isLifeSupport(module->getType())) {
            ++lifeSupport;
        }
    }
    double oxygen = station.getOxygen() - OXYGEN_USE_PER_TURN + OXYGEN_PER_LIFE_SUPPORT * lifeSupport;
    station.setOxygen(std::max(0.0, oxygen));
    LoggingProxy::log("Rules", "Конец хода " + std::to_string(progress.turnNumber)
        + ": кислород " + std::to_string(station.getOxygen())
        + " (работает систем жизнеобеспечения: " + std::to_string(lifeSupport) + ")");

    if (progress.turnNumber % METEOR_EVERY != 0 || station.size() == 0) return;

    size_t index = static_cast<size_t>(progress.turnNumber / METEOR_EVERY - 1) % station.size();
    Module* target = station.getModuleByIndex(index);
    double modifier = station.getEnvironment() ? station.getEnvironment()->getDamageModifier() : 1.0;
    int damage = static_cast<int>(METEOR_DAMAGE * modifier);

    target->getDurability().decrease(damage);
    station.setSafetyLevel(std::max(0, station.getSafetyLevel() - damage / 10));
    LoggingProxy::log("Rules", "АВАРИЯ: метеорит повредил модуль [" + target->getName() + "] на "
        + std::to_string(damage) + ", прочность " + std::to_string(target->getDurability().getValue()));

    if (target->getDurability().getValue() <= 0) {
        std::string name = target->getName();
        station.removeModuleById(target->getID());  
        station.setSafetyLevel(std::max(0, station.getSafetyLevel() - 20));
        LoggingProxy::log("Rules", "Модуль [" + name + "] разрушен");
    }
}

double SurvivalRules::getMaxEnergy() const { return 800.0; }
double SurvivalRules::getMaxOxygen() const { return 150.0; }
std::size_t SurvivalRules::getMaxModules() const { return 4; }    
int SurvivalRules::maxActionsPerTurn() const { return 1; }
int SurvivalRules::getTurnLimit() const { return turnsToSurvive_; }
int SurvivalRules::getHazardLevel() const { return 70; }