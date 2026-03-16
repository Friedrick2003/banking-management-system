#include "../include/User.h"
#include <iostream>
#include <iomanip>

User::User(const std::string& n, const std::string& e,
           const std::string& ph, const std::string& pin, bool admin) {
    userID         = Utils::generateID("USR");
    name           = n;
    email          = e;
    phone          = ph;
    pinHash        = Utils::hashPIN(pin);
    isAdmin        = admin;
    createdAt      = Utils::currentTimestamp();
    locked         = false;
    failedAttempts = 0;
}

bool User::verifyPIN(const std::string& pin) const {
    return pinHash == Utils::hashPIN(pin);
}

void User::changePIN(const std::string& newPin) {
    pinHash = Utils::hashPIN(newPin);
}

void User::displayProfile() const {
    Utils::printSection("Profile");
    std::cout << "  User ID  : " << BOLD << userID  << RESET << "\n"
              << "  Name     : " << name   << "\n"
              << "  Email    : " << email  << "\n"
              << "  Phone    : " << phone  << "\n"
              << "  Role     : " << (isAdmin ? std::string(CYAN)+"Admin"+RESET : "Customer") << "\n"
              << "  Accounts : " << accountIDs.size() << "\n"
              << "  Joined   : " << createdAt << "\n"
              << "  Status   : " << (locked
                                     ? std::string(RED)+"Locked"+RESET
                                     : std::string(GREEN)+"Active"+RESET) << "\n";
}
