#include "ChecksumUtil.h"

unsigned int ChecksumUtil::calculate(const std::string& data) {
    unsigned int checksum = 0;
    for (unsigned char c : data) {
        checksum ^= c;
        checksum = (checksum << 1) | (checksum >> 31); 
    }
    checksum ^= static_cast<unsigned int>(data.size());
    return checksum;
}