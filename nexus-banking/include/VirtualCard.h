#pragma once
#include <string>
#include <iostream>

struct VirtualCard {
    std::string cardID;
    std::string cardNumber;
    std::string expiryDate;
    std::string cvv;
    double      spendingLimit;
    bool        active;
    std::string createdAt;

    VirtualCard() = default;
    explicit VirtualCard(double limit);

    void display() const;
    void toggleActive() { active = !active; }
};
