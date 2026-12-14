#pragma once
#include <vector>
#include <string>
#include "ModuleData.h"
#include "ResourcesData.h"
#include "StationStateData.h"
#include "ActiveEventData.h"
#include "EnvironmentData.h"

class StationMemento {
private:
    std::vector<ModuleData> modulesData_;
    ResourcesData resourcesData_;
    StationStateData stateData_;
    std::vector<ActiveEventData> activeEventsData_;
    EnvironmentData environmentData_;
    int version_ = 1;
    unsigned int checksum_ = 0;

public:
    StationMemento() = default;

    void setModules(const std::vector<ModuleData>& modules) { modulesData_ = modules; }
    void setResources(const ResourcesData& res) { resourcesData_ = res; }
    void setState(const StationStateData& st) { stateData_ = st; }
    void setActiveEvents(const std::vector<ActiveEventData>& ev) { activeEventsData_ = ev; }
    void setEnvironment(const EnvironmentData& env) { environmentData_ = env; }
    void setVersion(int v) { version_ = v; }
    void setChecksum(unsigned int c) { checksum_ = c; }

    const std::vector<ModuleData>& getModules() const { return modulesData_; }
    const ResourcesData& getResources() const { return resourcesData_; }
    const StationStateData& getState() const { return stateData_; }
    const std::vector<ActiveEventData>& getActiveEvents() const { return activeEventsData_; }
    const EnvironmentData& getEnvironment() const { return environmentData_; }
    int getVersion() const { return version_; }
    unsigned int getChecksum() const { return checksum_; }
};