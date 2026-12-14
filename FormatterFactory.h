#pragma once
#include <memory>
#include <string>
#include "ILogFormatter.h"

class FormatterFactory {
public:
    static std::unique_ptr<ILogFormatter> createFormatter(const std::string& type);
};