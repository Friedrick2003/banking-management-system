#pragma once
#include "User.h"
#include "Account.h"
#include "Analytics.h"
#include <unordered_map>
#include <string>

class NexusBank {
public:
    NexusBank() = default;

    void seedDemoData();
    void run();

private:
    // ── Data stores ──
    std::unordered_map<std::string, User>    users;      // userID  -> User
    std::unordered_map<std::string, Account> accounts;   // accID   -> Account
    std::unordered_map<std::string, std::string> emailIndex; // email -> userID

    // ── Session ──
    User* loggedInUser = nullptr;
    bool  adminSession = false;

    // ── Helpers ──
    User*    findUserByEmail(const std::string& email);
    Account* findAccount(const std::string& id);
    bool     userOwnsAccount(const User& u, const std::string& accID);

    // ── Menus ──
    void displayMainMenu();
    void displayUserMenu();
    void displayAdminMenu();

    // ── Auth ──
    void doRegister();
    bool doLogin();
    bool doAdminLogin();

    // ── Account ops ──
    void openAccount();
    void listMyAccounts();
    void accountDetails();

    // ── Transactions ──
    void doDeposit();
    void doWithdraw();
    void doTransfer();
    void txHistory();

    // ── Features ──
    void smartAnalyticsMenu();
    void virtualCardsMenu();
    void currencyMenu();
    void myProfile();
    void changePIN();

    // ── Admin ──
    void adminListUsers();
    void adminUserDetails();
    void adminFreezeAccount();
    void adminLockUser();
    void adminAllAccounts();
    void adminStats();
};
