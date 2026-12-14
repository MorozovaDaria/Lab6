#include "FormatterFactory.h"
#include "TextFormatter.h"
#include "JsonFormatter.h"
#include "CsvFormatter.h"

std::unique_ptr<ILogFormatter> FormatterFactory::createFormatter(const std::string& type) {
    if (type == "text") {
        return std::make_unique<TextFormatter>();
    }
    if (type == "json") {
        return std::make_unique<JsonFormatter>();
    }
    if (type == "csv") {
        return std::make_unique<CsvFormatter>();
    }
    return std::make_unique<TextFormatter>();
}