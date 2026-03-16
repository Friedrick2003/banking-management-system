#include "../include/VirtualCard.h"
#include "../include/Utils.h"
#include <random>
#include <ctime>
#include <iomanip>
#include <iostream>

VirtualCard::VirtualCard(double limit) {
    cardID       = Utils::generateID("VC");
    cardNumber   = Utils::generateCardNumber();
    time_t t     = time(nullptr) + 3 * 365 * 24 * 3600;
    char buf[8];
    strftime(buf, sizeof(buf), "%m/%y", localtime(&t));
    expiryDate   = std::string(buf);
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> d3(100, 999);
    cvv          = std::to_string(d3(rng));
    spendingLimit = limit;
    active       = true;
    createdAt    = Utils::currentTimestamp();
}

void VirtualCard::display() const {
    std::cout << "\n  " << CYAN
              << "+----------------------------------+\n"
              << "|  " << BOLD << "NEXUS VIRTUAL CARD" << RESET << CYAN
              << "               |\n"
              << "|  " << WHITE << cardNumber << CYAN
              << "           |\n"
              << "|  Exp: " << WHITE << expiryDate << CYAN
              << "    CVV: " << WHITE << cvv << CYAN
              << "           |\n"
              << "|  Limit: " << WHITE << "$" << std::fixed
              << std::setprecision(2) << spendingLimit << CYAN
              << "   " << (active ? std::string(GREEN) + "[ACTIVE]"
                                  : std::string(RED)   + "[INACTIVE]")
              << CYAN << "  |\n"
              << "+----------------------------------+\n" << RESET;
}
