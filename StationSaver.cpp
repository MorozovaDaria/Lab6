#include "StationSaver.h"
#include "ChecksumUtil.h"
#include "LoggingProxy.h"
#include <fstream>
#include <sstream>
#include <iomanip>

bool StationSaver::save(const CommandCenter& center, const std::string& filename) {
    StationMemento memento = center.createMemento();

    std::ostringstream body;

    const auto& modules = memento.getModules();
    body << "MODULES " << modules.size() << "\n";
    for (const auto& m : modules) {
        body << m.type << "|" << m.id << "|" << m.name << "|"
            << m.durability << "|" << (m.isActive ? 1 : 0) << "|"
            << m.position << "|" << m.effectiveness << "|"
            << m.energyConsumption << "|" << m.capacity << "\n";
    }

    const auto& res = memento.getResources();
    body << "RESOURCES\n";
    body << res.energy << "|" << res.oxygen << "|" << res.safetyLevel << "\n";

    const auto& st = memento.getState();
    body << "STATE\n";
    body << st.maxModules << "|" << st.currentModules << "|"
        << st.environmentType << "|" << st.saveTimestamp << "\n";

    const auto& env = memento.getEnvironment();
    body << "ENVIRONMENT\n";
    body << env.type << "|" << env.hazardLevel << "\n";

    body << "EVENTS " << memento.getActiveEvents().size() << "\n";
    for (const auto& e : memento.getActiveEvents()) {
        body << e.type << "|" << e.strength << "|" << e.remainingTime
            << "|" << e.affectedModuleIndex << "\n";
    }

    body << "END\n";

    std::string bodyStr = body.str();
    unsigned int checksum = ChecksumUtil::calculate(bodyStr);

    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        LoggingProxy::log("SAVE", "Не удалось открыть файл для записи: " + filename);
        return false;
    }

    file << "STATION_SAVE_V1\n";
    file << "VERSION 1\n";
    file << "ALGORITHM XOR\n";
    file << "CHECKSUM " << checksum << "\n";
    file << bodyStr;

    if (!file.good()) {
        LoggingProxy::log("SAVE", "Ошибка записи в файл: " + filename);
        return false;
    }

    LoggingProxy::log("SAVE", "Состояние успешно сохранено в " + filename);
    return true;
}