#include "hash.h"
#include <sstream>
#include <iomanip>
#include <functional>

// Simple hash (used for brute force demonstration)
std::string simpleHash(const std::string& input) {

    int hash = 0;

    for (char c : input) {
        hash += c;
        hash *= 31;
    }

    return std::to_string(hash);
}

// Pseudo SHA256 using std::hash for demonstration
std::string sha256(const std::string& input) {

    std::hash<std::string> hasher;
    size_t hashed = hasher(input);

    std::stringstream ss;
    ss << std::hex << hashed;

    return ss.str();
}