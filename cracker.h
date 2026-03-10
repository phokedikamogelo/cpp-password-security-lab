#ifndef CRACKER_H
#define CRACKER_H

#include <string>
#include <vector>

std::string crackPassword(const std::string& targetHash, const std::vector<std::string>& wordlist);
std::string bruteForceCrack(const std::string& targetHash);

#endif