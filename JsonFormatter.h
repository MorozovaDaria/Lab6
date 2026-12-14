#pragma once
#include "ILogFormatter.h"

class JsonFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;

private:
    static std::string escape(const std::string& str);
};