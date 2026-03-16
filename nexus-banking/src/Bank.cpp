#include "../include/Bank.h"
#include "../include/Utils.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>

// ── Helpers ───────────────────────────────────────────────

User* NexusBank::findUserByEmail(const std::string& email) {
    auto it = emailIndex.find(email);
    if (it == emailIndex.end()) return nullptr;
    auto uit = users.find(it->second);
    if (uit == users.end()) return nullptr;
    return &uit->second;
}

Account* NexusBank::findAccount(const std::string& id) {
    auto it = accounts.find(id);
    if (it == accounts.end()) return nullptr;
    return &it->second;
}

bool NexusBank::userOwnsAccount(const User& u, const std::string& accID) {
    Account* acc = findAccount(accID);
    if (!acc) return false;
    if (acc->ownerID == u.userID) return true;
    for (auto& co : acc->coOwnerIDs)
        if (co == u.userID) return true;
    return false;
}

// ── Seed data ─────────────────────────────────────────────

void NexusBank::seedDemoData() {
    User admin("Nexus Admin", "admin@nexus.io", "+1-000-0000", "admin123", true);
    emailIndex[admin.email] = admin.userID;
    users[admin.userID] = admin;

    User demo("Marcus Osei", "marcus@demo.com", "+1-555-1234", "1234");
    Account savings(demo.userID, AccountType::SAVINGS,  Currency::USD, 5000.00);
    Account checking(demo.userID, AccountType::CHECKING, Currency::USD, 1200.00);
    savings.deposit(500, "Salary deposit");
    savings.withdraw(200, "Netflix subscription");
    checking.deposit(300, "Freelance payment");
    checking.withdraw(80, "Groceries");

    demo.accountIDs = {savings.accountID, checking.accountID};
    emailIndex[demo.email] = demo.userID;
    users[demo.userID] = demo;
    accounts[savings.accountID]  = savings;
    accounts[checking.accountID] = checking;

    Utils::printInfo("Demo: marcus@demo.com / PIN 1234");
    Utils::printInfo("Admin: admin@nexus.io / PIN admin123");
}

// ── Menus ─────────────────────────────────────────────────

void NexusBank::displayMainMenu() {
    Utils::printHeader();
    std::cout << "\n  [1]  Login\n"
                 "  [2]  Register\n"
                 "  [3]  Admin Login\n"
                 "  [0]  Exit\n\n  > ";
}

void NexusBank::displayUserMenu() {
    Utils::printHeader();
    std::cout << CYAN << "  " << BOLD << loggedInUser->name << RESET << CYAN
              << "  |  " << Utils::currentTimestamp() << RESET << "\n\n"
              << "  -- ACCOUNTS ----------\n"
              << "  [1]  My Accounts\n"
              << "  [2]  Open New Account\n"
              << "  [3]  Account Details\n"
              << "\n  -- TRANSACTIONS ------\n"
              << "  [4]  Deposit\n"
              << "  [5]  Withdraw\n"
              << "  [6]  Transfer\n"
              << "  [7]  Transaction History\n"
              << "\n  -- FEATURES ----------\n"
              << "  [8]  Smart Analytics\n"
              << "  [9]  Virtual Cards\n"
              << "  [10] Currency Exchange\n"
              << "  [11] My Profile\n"
              << "  [12] Change PIN\n"
              << "\n  [0]  Logout\n\n  > ";
}

void NexusBank::displayAdminMenu() {
    Utils::printHeader();
    std::cout << RED << "  [ADMIN PANEL]\n" << RESET
              << "  [1]  List All Users\n"
              << "  [2]  View User Details\n"
              << "  [3]  Freeze / Unfreeze Account\n"
              << "  [4]  Lock / Unlock User\n"
              << "  [5]  View All Accounts\n"
              << "  [6]  System Statistics\n"
              << "  [0]  Logout\n\n  > ";
}

// ── Auth ──────────────────────────────────────────────────

void NexusBank::doRegister() {
    Utils::printSection("Create Your Nexus Account");
    std::string name, email, phone, pin, confirm;
    std::cout << "  Full name  : "; std::cin.ignore(); std::getline(std::cin, name);
    std::cout << "  Email      : "; std::getline(std::cin, email);
    std::cout << "  Phone      : "; std::getline(std::cin, phone);
    if (emailIndex.count(email)) { Utils::printError("Email already registered."); Utils::pause(); return; }
    std::cout << "  Create PIN : "; std::getline(std::cin, pin);
    if (pin.length() < 4) { Utils::printError("PIN must be >= 4 chars."); Utils::pause(); return; }
    std::cout << "  Confirm PIN: "; std::getline(std::cin, confirm);
    if (pin != confirm) { Utils::printError("PINs do not match."); Utils::pause(); return; }
    User user(name, email, phone, pin);
    emailIndex[email] = user.userID;
    users[user.userID] = user;
    Utils::printSuccess("Registered! Your ID: " + user.userID);
    Utils::pause();
}

bool NexusBank::doLogin() {
    Utils::printSection("Login");
    std::string email, pin;
    std::cout << "  Email : "; std::cin.ignore(); std::getline(std::cin, email);
    std::cout << "  PIN   : "; std::getline(std::cin, pin);
    User* u = findUserByEmail(email);
    if (!u) { Utils::printError("User not found."); Utils::pause(); return false; }
    if (u->locked) { Utils::printError("Account locked."); Utils::pause(); return false; }
    if (!u->verifyPIN(pin)) {
        u->failedAttempts++;
        if (u->failedAttempts >= 3) { u->locked = true; Utils::printError("Account locked after 3 attempts."); }
        else Utils::printError("Wrong PIN. Attempts left: " + std::to_string(3 - u->failedAttempts));
        Utils::pause(); return false;
    }
    u->failedAttempts = 0;
    loggedInUser = u;
    adminSession = false;
    Utils::printSuccess("Welcome, " + u->name + "!");
    Utils::pause();
    return true;
}

bool NexusBank::doAdminLogin() {
    Utils::printSection("Admin Login");
    std::string email, pin;
    std::cout << "  Email : "; std::cin.ignore(); std::getline(std::cin, email);
    std::cout << "  PIN   : "; std::getline(std::cin, pin);
    User* u = findUserByEmail(email);
    if (!u || !u->isAdmin) { Utils::printError("Not an admin."); Utils::pause(); return false; }
    if (!u->verifyPIN(pin)) { Utils::printError("Invalid PIN."); Utils::pause(); return false; }
    loggedInUser = u;
    adminSession = true;
    Utils::printSuccess("Admin session started.");
    Utils::pause();
    return true;
}

// ── Account ops ───────────────────────────────────────────

void NexusBank::openAccount() {
    Utils::printSection("Open New Account");
    std::cout << "  [1] Savings  [2] Checking  [3] Joint\n  > ";
    int tc; std::cin >> tc;
    AccountType type = (tc == 2) ? AccountType::CHECKING
                     : (tc == 3) ? AccountType::JOINT
                                 : AccountType::SAVINGS;
    std::cout << "  [1]USD [2]EUR [3]GBP [4]INR [5]JPY [6]CAD [7]AUD\n  > ";
    int cc; std::cin >> cc;
    if (cc < 1 || cc > 7) cc = 1;
    Currency cur = static_cast<Currency>(cc - 1);
    double init = 0;
    std::cout << "  Initial deposit (0 = skip): "; std::cin >> init;

    Account acc(loggedInUser->userID, type, cur, init);

    if (type == AccountType::JOINT) {
        std::string coEmail;
        std::cout << "  Co-owner email (blank to skip): ";
        std::cin.ignore(); std::getline(std::cin, coEmail);
        if (!coEmail.empty()) {
            User* co = findUserByEmail(coEmail);
            if (co) { acc.coOwnerIDs.push_back(co->userID); co->accountIDs.push_back(acc.accountID); }
            else Utils::printInfo("Co-owner not found, skipped.");
        }
    }

    loggedInUser->accountIDs.push_back(acc.accountID);
    accounts[acc.accountID] = acc;
    Utils::printSuccess("Account opened! ID: " + acc.accountID);
    Utils::pause();
}

void NexusBank::listMyAccounts() {
    Utils::printSection("My Accounts");
    if (loggedInUser->accountIDs.empty()) { Utils::printInfo("No accounts yet."); Utils::pause(); return; }
    for (auto& id : loggedInUser->accountIDs) {
        Account* acc = findAccount(id);
        if (acc) acc->displaySummary();
    }
    Utils::pause();
}

void NexusBank::accountDetails() {
    Utils::printSection("Account Details");
    std::string id;
    std::cout << "  Account ID: "; std::cin.ignore(); std::getline(std::cin, id);
    Account* acc = findAccount(id);
    if (!acc || !userOwnsAccount(*loggedInUser, id)) { Utils::printError("Not found or access denied."); Utils::pause(); return; }
    acc->displayFull();
    Utils::pause();
}

// ── Transactions ──────────────────────────────────────────

void NexusBank::doDeposit() {
    Utils::printSection("Deposit");
    std::string id; double amount;
    std::cout << "  Account ID : "; std::cin.ignore(); std::getline(std::cin, id);
    Account* acc = findAccount(id);
    if (!acc || !userOwnsAccount(*loggedInUser, id)) { Utils::printError("Access denied."); Utils::pause(); return; }
    std::cout << "  Amount     : "; std::cin >> amount;
    std::string desc; std::cin.ignore(); std::cout << "  Note       : "; std::getline(std::cin, desc);
    if (desc.empty()) desc = "Manual deposit";
    if (acc->deposit(amount, desc)) Utils::printSuccess("Deposited $" + std::to_string(amount));
    else Utils::printError("Deposit failed.");
    Utils::pause();
}

void NexusBank::doWithdraw() {
    Utils::printSection("Withdraw");
    std::string id; double amount;
    std::cout << "  Account ID : "; std::cin.ignore(); std::getline(std::cin, id);
    Account* acc = findAccount(id);
    if (!acc || !userOwnsAccount(*loggedInUser, id)) { Utils::printError("Access denied."); Utils::pause(); return; }
    if (acc->frozen) { Utils::printError("Account is frozen."); Utils::pause(); return; }
    std::cout << "  Amount     : "; std::cin >> amount;
    std::string desc; std::cin.ignore(); std::cout << "  Note       : "; std::getline(std::cin, desc);
    if (desc.empty()) desc = "Manual withdrawal";
    if (acc->withdraw(amount, desc)) Utils::printSuccess("Withdrawn $" + std::to_string(amount));
    else Utils::printError("Insufficient funds.");
    Utils::pause();
}

void NexusBank::doTransfer() {
    Utils::printSection("Instant Transfer");
    std::string fromID, toID; double amount;
    std::cout << "  From Account ID : "; std::cin.ignore(); std::getline(std::cin, fromID);
    Account* from = findAccount(fromID);
    if (!from || !userOwnsAccount(*loggedInUser, fromID)) { Utils::printError("Source access denied."); Utils::pause(); return; }
    if (from->frozen) { Utils::printError("Source frozen."); Utils::pause(); return; }
    std::cout << "  To Account ID   : "; std::getline(std::cin, toID);
    Account* to = findAccount(toID);
    if (!to) { Utils::printError("Destination not found."); Utils::pause(); return; }
    std::cout << "  Amount          : "; std::cin >> amount;
    if (amount <= 0 || amount > from->balance) { Utils::printError("Invalid amount."); Utils::pause(); return; }
    double toAmount = (from->currency == to->currency)
                    ? amount : convertCurrency(amount, from->currency, to->currency);
    from->addTransferOut(amount, toID);
    to->addTransferIn(toAmount, fromID);
    Utils::printSuccess("Transfer complete!");
    std::cout << "  " << currencyStr(from->currency) << " " << amount
              << "  ->  " << currencyStr(to->currency) << " "
              << std::fixed << std::setprecision(2) << toAmount << "\n";
    Utils::pause();
}

void NexusBank::txHistory() {
    Utils::printSection("Transaction History");
    std::string id;
    std::cout << "  Account ID: "; std::cin.ignore(); std::getline(std::cin, id);
    Account* acc = findAccount(id);
    if (!acc || !userOwnsAccount(*loggedInUser, id)) { Utils::printError("Access denied."); Utils::pause(); return; }
    if (acc->transactions.empty()) { Utils::printInfo("No transactions."); Utils::pause(); return; }
    std::cout << "\n  " << DIM << "Timestamp            Type          Amount     Note\n" << RESET
              << "  " << std::string(72, '-') << "\n";
    int start = std::max(0, (int)acc->transactions.size() - 20);
    for (int i = start; i < (int)acc->transactions.size(); ++i)
        acc->transactions[i].display();
    Utils::pause();
}

// ── Features ──────────────────────────────────────────────

void NexusBank::smartAnalyticsMenu() {
    Analytics::displaySmartInsights(loggedInUser->accountIDs, accounts);
    Utils::pause();
}

void NexusBank::virtualCardsMenu() {
    Utils::printSection("Virtual Cards");
    std::string id;
    std::cout << "  Account ID: "; std::cin.ignore(); std::getline(std::cin, id);
    Account* acc = findAccount(id);
    if (!acc || !userOwnsAccount(*loggedInUser, id)) { Utils::printError("Access denied."); Utils::pause(); return; }
    std::cout << "  [1] Issue card  [2] View cards\n  > "; int ch; std::cin >> ch;
    if (ch == 1) {
        double limit; std::cout << "  Spending limit $: "; std::cin >> limit;
        VirtualCard* vc = acc->issueVirtualCard(limit);
        Utils::printSuccess("Card issued!");
        vc->display();
    } else {
        if (acc->virtualCards.empty()) Utils::printInfo("No cards yet.");
        else for (auto& vc : acc->virtualCards) vc.display();
    }
    Utils::pause();
}

void NexusBank::currencyMenu() {
    Analytics::displayCurrencyTable();
    Analytics::currencyConverter();
    Utils::pause();
}

void NexusBank::myProfile() {
    loggedInUser->displayProfile();
    Utils::printSection("Linked Accounts");
    for (auto& id : loggedInUser->accountIDs) {
        Account* acc = findAccount(id);
        if (acc) acc->displaySummary();
    }
    Utils::pause();
}

void NexusBank::changePIN() {
    Utils::printSection("Change PIN");
    std::string oldPIN, newPIN, confirm;
    std::cout << "  Current PIN: "; std::cin.ignore(); std::getline(std::cin, oldPIN);
    if (!loggedInUser->verifyPIN(oldPIN)) { Utils::printError("Incorrect PIN."); Utils::pause(); return; }
    std::cout << "  New PIN    : "; std::getline(std::cin, newPIN);
    if (newPIN.length() < 4) { Utils::printError("Too short."); Utils::pause(); return; }
    std::cout << "  Confirm    : "; std::getline(std::cin, confirm);
    if (newPIN != confirm) { Utils::printError("PINs do not match."); Utils::pause(); return; }
    loggedInUser->changePIN(newPIN);
    Utils::printSuccess("PIN updated.");
    Utils::pause();
}

// ── Admin ─────────────────────────────────────────────────

void NexusBank::adminListUsers() {
    Utils::printSection("All Users");
    std::cout << "\n  " << BOLD << std::setw(14) << "UserID" << std::setw(22) << "Name"
              << std::setw(28) << "Email" << std::setw(8) << "Accs" << RESET << "\n"
              << "  " << std::string(74, '-') << "\n";
    for (auto& [id, u] : users)
        std::cout << "  " << std::setw(14) << u.userID << std::setw(22) << u.name
                  << std::setw(28) << u.email << std::setw(8) << u.accountIDs.size()
                  << "  " << (u.locked ? std::string(RED)+"Locked"+RESET : std::string(GREEN)+"Active"+RESET) << "\n";
    Utils::pause();
}

void NexusBank::adminUserDetails() {
    Utils::printSection("User Details");
    std::string uid; std::cout << "  User ID: "; std::cin.ignore(); std::getline(std::cin, uid);
    if (!users.count(uid)) { Utils::printError("Not found."); Utils::pause(); return; }
    users[uid].displayProfile();
    for (auto& aid : users[uid].accountIDs) {
        Account* acc = findAccount(aid);
        if (acc) acc->displayFull();
    }
    Utils::pause();
}

void NexusBank::adminFreezeAccount() {
    Utils::printSection("Freeze / Unfreeze Account");
    std::string aid; std::cout << "  Account ID: "; std::cin.ignore(); std::getline(std::cin, aid);
    Account* acc = findAccount(aid);
    if (!acc) { Utils::printError("Not found."); Utils::pause(); return; }
    acc->frozen = !acc->frozen;
    Utils::printSuccess(acc->frozen ? "Account frozen." : "Account unfrozen.");
    Utils::pause();
}

void NexusBank::adminLockUser() {
    Utils::printSection("Lock / Unlock User");
    std::string uid; std::cout << "  User ID: "; std::cin.ignore(); std::getline(std::cin, uid);
    if (!users.count(uid)) { Utils::printError("Not found."); Utils::pause(); return; }
    users[uid].locked = !users[uid].locked;
    users[uid].failedAttempts = 0;
    Utils::printSuccess(users[uid].locked ? "User locked." : "User unlocked.");
    Utils::pause();
}

void NexusBank::adminAllAccounts() {
    Utils::printSection("All Accounts");
    std::cout << "\n  " << BOLD << std::setw(14) << "AccID" << std::setw(12) << "Owner"
              << std::setw(12) << "Type" << std::setw(8) << "Curr"
              << std::setw(14) << "Balance" << RESET << "\n"
              << "  " << std::string(64, '-') << "\n";
    for (auto& [id, a] : accounts)
        std::cout << "  " << std::setw(14) << a.accountID << std::setw(12) << a.ownerID
                  << std::setw(12) << accountTypeStr(a.type) << std::setw(8) << currencyStr(a.currency)
                  << std::setw(14) << std::fixed << std::setprecision(2) << a.balance
                  << (a.frozen ? std::string("  ") + RED + "[FROZEN]" + RESET : "") << "\n";
    Utils::pause();
}

void NexusBank::adminStats() {
    Utils::printSection("System Statistics");
    double totalAssets = 0; int totalTx = 0;
    for (auto& [id, a] : accounts) { totalAssets += a.balance; totalTx += a.transactions.size(); }
    std::cout << "  Total Users       : " << users.size()    << "\n"
              << "  Total Accounts    : " << accounts.size() << "\n"
              << "  Total Transactions: " << totalTx         << "\n"
              << "  Total Assets (USD): " << BOLD << GREEN << "$"
              << std::fixed << std::setprecision(2) << totalAssets << RESET << "\n";
    Utils::pause();
}

// ── Main loop ─────────────────────────────────────────────

void NexusBank::run() {
    int choice;
    while (true) {
        Utils::clearScreen();

        if (adminSession && loggedInUser) {
            displayAdminMenu(); std::cin >> choice;
            switch (choice) {
                case 1: adminListUsers();    break;
                case 2: adminUserDetails();  break;
                case 3: adminFreezeAccount();break;
                case 4: adminLockUser();     break;
                case 5: adminAllAccounts();  break;
                case 6: adminStats();        break;
                case 0: loggedInUser = nullptr; adminSession = false; break;
            }
            continue;
        }

        if (loggedInUser && !adminSession) {
            displayUserMenu(); std::cin >> choice;
            switch (choice) {
                case  1: listMyAccounts();      break;
                case  2: openAccount();         break;
                case  3: accountDetails();      break;
                case  4: doDeposit();           break;
                case  5: doWithdraw();          break;
                case  6: doTransfer();          break;
                case  7: txHistory();           break;
                case  8: smartAnalyticsMenu();  break;
                case  9: virtualCardsMenu();    break;
                case 10: currencyMenu();        break;
                case 11: myProfile();           break;
                case 12: changePIN();           break;
                case  0: loggedInUser = nullptr; break;
            }
            continue;
        }

        displayMainMenu(); std::cin >> choice;
        switch (choice) {
            case 1: doLogin();       break;
            case 2: doRegister();    break;
            case 3: doAdminLogin();  break;
            case 0:
                std::cout << "\n" << CYAN << "  Thank you for banking with Nexus. Goodbye!\n\n" << RESET;
                return;
        }
    }
}
