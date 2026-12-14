#pragma once
#include <string>
#include <fstream>

class FileValidator {
public:
    static bool validate(const std::string& filename);
    static bool validateSignature(std::istream& in);
    static bool validateVersion(std::istream& in, int expectedVersion = 1);
    static bool validateChecksum(const std::string& body, unsigned int expectedChecksum);
};