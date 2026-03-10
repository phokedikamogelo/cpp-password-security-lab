#include <iostream>
#include <string>

void analyzeStrength(const std::string& password) {

    int score = 0;

    if (password.length() >= 8) score++;
    if (password.find_first_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ") != std::string::npos) score++;
    if (password.find_first_of("0123456789") != std::string::npos) score++;
    if (password.find_first_of("!@#$%^&*") != std::string::npos) score++;

    std::cout << "\n[ PASSWORD STRENGTH ]\n";

    if (score <= 1)
        std::cout << "Weak password\n";
    else if (score == 2)
        std::cout << "Moderate password\n";
    else if (score >= 3)
        std::cout << "Strong password\n";
}