#pragma once
#include <string>
#include <ctime>
#include <random>
#include <sstream>
#include <iomanip>
#include <functional>
#include <iostream>

// ── ANSI Colors ────────────────────────────────
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"
#define DIM     "\033[2m"
#define RESET   "\033[0m"

namespace Utils {

    inline std::string currentTimestamp() {
        time_t now = time(nullptr);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
        return std::string(buf);
    }

    inline std::string generateID(const std::string& prefix, int len = 8) {
        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> dist(0, 9);
        std::string id = prefix;
        for (int i = 0; i < len; ++i) id += std::to_string(dist(rng));
        return id;
    }

    inline std::string generateCardNumber() {
        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> d(0, 9);
        std::string num;
        for (int g = 0; g < 4; ++g) {
            for (int i = 0; i < 4; ++i) num += std::to_string(d(rng));
            if (g < 3) num += " ";
        }
        return num;
    }

    inline std::string hashPIN(const std::string& pin) {
        size_t h = std::hash<std::string>{}(pin + "nexus_salt_2025");
        std::ostringstream oss;
        oss << std::hex << h;
        return oss.str();
    }

    inline void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    inline void setConsoleUTF8() {
#ifdef _WIN32
        system("chcp 65001 > nul");
#endif
    }

    inline void pause() {
        std::cout << "\n  Press Enter to continue...";
        std::cin.ignore(1000, '\n');
        std::cin.get();
    }

    inline void printSuccess(const std::string& msg) {
        std::cout << GREEN << "  [OK] " << msg << RESET << "\n";
    }
    inline void printError(const std::string& msg) {
        std::cout << RED << "  [!!] " << msg << RESET << "\n";
    }
    inline void printInfo(const std::string& msg) {
        std::cout << YELLOW << "  [>>] " << msg << RESET << "\n";
    }
    inline void printSection(const std::string& title) {
        std::cout << "\n" << CYAN << "  -- " << BOLD << title << RESET
                  << CYAN << " " << std::string(40 - title.size(), '-') << "\n" << RESET;
    }
    inline void printHeader() {
        std::cout << CYAN << BOLD;
        std::cout << "\n +=======================================================+\n";
        std::cout <<   " |   NEXUS  --  Next-gen Digital Banking Platform       |\n";
        std::cout <<   " +=======================================================+\n";
        std::cout << RESET;
    }

} // namespace Utils
