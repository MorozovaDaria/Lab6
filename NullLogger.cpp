#include "NullLogger.h"

void NullLogger::log(const LogEvent&) {
   
}

void NullLogger::setFormatter(std::unique_ptr<ILogFormatter>) {
   
}