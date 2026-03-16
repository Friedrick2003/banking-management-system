#pragma once
#include "Utils.h"
#include <string>
#include <vector>

class User {
public:
    std::string             userID;
    std::string             name;
    std::string             email;
    std::string             phone;
    std::string             pinHash;
    bool                    isAdmin;
    std::string             createdAt;
    std::vector<std::string> accountIDs;
    bool                    locked;
    int                     failedAttempts;

    User() = default;
    User(const std::string& n, const std::string& e,
         const std::string& ph, const std::string& pin, bool admin = false);

    bool verifyPIN(const std::string& pin) const;
    void changePIN(const std::string& newPin);
    void displayProfile() const;
};
