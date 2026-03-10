#include "cracker.h"
#include "hash.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <atomic>

std::atomic<bool> found(false);
std::string result = "";

void worker(const std::string& chars, const std::string& targetHash, int start, int end, int& attempts) {

    for (int i = start; i < end && !found; i++) {

        char c1 = chars[i];

        for (char c2 : chars) {

            std::string guess = std::string(1, c1) + c2;

            attempts++;

            if (simpleHash(guess) == targetHash) {

                result = guess;
                found = true;
                return;

            }
        }
    }
}

std::string crackPassword(const std::string& targetHash, const std::vector<std::string>& wordlist) {

    for (const std::string& word : wordlist) {

        if (simpleHash(word) == targetHash) {
            return word;
        }

    }

    return "";
}


std::string bruteForceCrack(const std::string& targetHash) {

    std::string chars = "abcdefghijklmnopqrstuvwxyz0123456789";

    int attempts = 0;

    auto start = std::chrono::high_resolution_clock::now();

    int threadCount = 4;
    int range = chars.size() / threadCount;

    std::vector<std::thread> threads;

    for (int i = 0; i < threadCount; i++) {

        int startIndex = i * range;
        int endIndex = (i == threadCount - 1) ? chars.size() : startIndex + range;

        threads.emplace_back(worker, chars, targetHash, startIndex, endIndex, std::ref(attempts));
    }

    for (auto& t : threads) {
        t.join();
    }

    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> elapsed = end - start;

    std::cout << "\n[ CRACKING STATS ]\n";
    std::cout << "Attempts: " << attempts << std::endl;
    std::cout << "Time: " << elapsed.count() << " seconds\n";

    return result;
}