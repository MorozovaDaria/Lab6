#include "FileLogger.h"
#include "TextFormatter.h"
#include <iostream>

FileLogger::FileLogger(const std::string& filename)
    : filename_(filename), formatter_(std::make_unique<TextFormatter>()) {
    file_.open(filename_, std::ios::app);
    if (file_.is_open()) {
        file_.imbue(std::locale("")); 
    }
}

FileLogger::FileLogger(const std::string& filename, std::unique_ptr<ILogFormatter> formatter)
    : filename_(filename), formatter_(std::move(formatter)) {
    file_.open(filename_, std::ios::app);
    if (!file_.is_open()) {
        std::cerr << "FileLogger: cannot open file " << filename_ << std::endl;
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.close();
    }
}

void FileLogger::log(const LogEvent& event) {
    if (file_.is_open() && formatter_) {
        file_ << formatter_->format(event) << std::endl;
        file_.flush();
    }
}

void FileLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}

bool FileLogger::isOpen() const {
    return file_.is_open();
}