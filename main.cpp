#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "hash.h"
#include "cracker.h"

void analyzeStrength(const std::string& password);

int main() {

    std::cout << "=================================\n";
    std::cout << "   PASSWORD SECURITY LAB TOOL\n";
    std::cout << "=================================\n";

    std::string password;

    std::cout << "\nEnter password to test: ";
    std::cin >> password;

    analyzeStrength(password);

    std::string hashed = simpleHash(password);

    std::cout << "\n[ HASH GENERATED ]\n";
    std::cout << hashed << "\n";

    std::vector<std::string> wordlist;

    std::ifstream file("common_passwords.txt");

    std::string line;

    while (getline(file, line)) {
        wordlist.push_back(line);
    }

    std::cout << "\n[ WORDLIST ATTACK ]\n";

    std::string cracked = crackPassword(hashed, wordlist);

    if (!cracked.empty()) {

        std::cout << "Password cracked using wordlist: " << cracked << "\n";

    }
    else {

        std::cout << "Not found in wordlist.\n";

    }

    std::cout << "\n[ BRUTE FORCE ATTACK ]\n";

    std::string brute = bruteForceCrack(hashed);

    if (!brute.empty()) {

        std::cout << "Password cracked: " << brute << "\n";

    }
    else {

        std::cout << "Password not cracked.\n";

    }

    std::cout << "\n=================================\n";

    return 0;
}