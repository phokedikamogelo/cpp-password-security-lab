#ifndef HASH_H
#define HASH_H

#include <string>

std::string simpleHash(const std::string& input);
std::string sha256(const std::string& input);

#endif