#include "ConsoleLogger.h"
#include "TextFormatter.h"
#include <iostream>

ConsoleLogger::ConsoleLogger()
    : formatter_(std::make_unique<TextFormatter>()) {
}

ConsoleLogger::ConsoleLogger(std::unique_ptr<ILogFormatter> formatter)
    : formatter_(std::move(formatter)) {
}

void ConsoleLogger::log(const LogEvent& event) {
    if (formatter_) {
        std::cout << formatter_->format(event) << std::endl;
    }
}

void ConsoleLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}