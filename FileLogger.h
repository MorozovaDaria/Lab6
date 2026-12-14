#pragma once
#include "ILogger.h"
#include <fstream>
#include <memory>
#include <string>

class FileLogger : public ILogger {
private:
    std::ofstream file_;
    std::unique_ptr<ILogFormatter> formatter_;
    std::string filename_;

public:
    explicit FileLogger(const std::string& filename);
    FileLogger(const std::string& filename, std::unique_ptr<ILogFormatter> formatter);
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;

    bool isOpen() const;
};