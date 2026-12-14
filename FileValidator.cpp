#include "FileValidator.h"
#include "ChecksumUtil.h"
#include <iostream>
#include <sstream>

bool FileValidator::validate(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    if (!validateSignature(file)) return false;
    if (!validateVersion(file)) return false;

    std::string algoLine;
    std::getline(file, algoLine);
    if (!algoLine.empty() && algoLine.back() == '\r') algoLine.pop_back();

    std::string checksumLine;
    std::getline(file, checksumLine);
    if (!checksumLine.empty() && checksumLine.back() == '\r') checksumLine.pop_back();
    std::istringstream iss(checksumLine);
    std::string key;
    unsigned int expectedChecksum = 0;
    if (!(iss >> key >> expectedChecksum) || key != "CHECKSUM") {
        return false;
    }

    std::ostringstream bodyStream;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        bodyStream << line << "\n";
    }
    std::string body = bodyStream.str();

    return validateChecksum(body, expectedChecksum);
}

bool FileValidator::validateSignature(std::istream& in) {
    std::string signature;
    std::getline(in, signature);
    if (!signature.empty() && signature.back() == '\r') signature.pop_back();
    return signature == "STATION_SAVE_V1";
}

bool FileValidator::validateVersion(std::istream& in, int expectedVersion) {
    std::string line;
    std::getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();

    std::istringstream iss(line);
    std::string key;
    int version = 0;
    if (!(iss >> key >> version) || key != "VERSION") {
        return false;
    }
    return version == expectedVersion;
}

bool FileValidator::validateChecksum(const std::string& body, unsigned int expectedChecksum) {
    unsigned int calculated = ChecksumUtil::calculate(body);
    return calculated == expectedChecksum;
}