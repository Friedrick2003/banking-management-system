#include "../include/Account.h"
#include "../include/Utils.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <ctime>

Account::Account(const std::string& owner, AccountType t, Currency c, double initialDeposit) {
    accountID = Utils::generateID("ACC");
    ownerID   = owner;
    type      = t;
    currency  = c;
    balance   = 0.0;
    frozen    = false;
    createdAt = Utils::currentTimestamp();
    if (initialDeposit > 0)
        deposit(initialDeposit, "Account opening deposit");
}

void Account::recordTransaction(TxType txType, double amount, const std::string& desc) {
    Transaction tx;
    tx.txID        = Utils::generateID("TX");
    tx.type        = txType;
    tx.amount      = amount;
    tx.currency    = currency;
    tx.description = desc;
    tx.timestamp   = Utils::currentTimestamp();
    tx.balanceAfter= balance;
    transactions.push_back(tx);
}

bool Account::deposit(double amount, const std::string& desc) {
    if (amount <= 0) return false;
    balance += amount;
    recordTransaction(TxType::DEPOSIT, amount, desc);
    return true;
}

bool Account::withdraw(double amount, const std::string& desc) {
    if (amount <= 0 || amount > balance || frozen) return false;
    balance -= amount;
    recordTransaction(TxType::WITHDRAWAL, amount, desc);
    return true;
}

void Account::addTransferIn(double amount, const std::string& fromAcc) {
    balance += amount;
    recordTransaction(TxType::TRANSFER_IN, amount, "Transfer from " + fromAcc);
}

void Account::addTransferOut(double amount, const std::string& toAcc) {
    balance -= amount;
    recordTransaction(TxType::TRANSFER_OUT, amount, "Transfer to " + toAcc);
}

VirtualCard* Account::issueVirtualCard(double limit) {
    virtualCards.emplace_back(limit);
    return &virtualCards.back();
}

double Account::monthlySpending() const {
    time_t now = time(nullptr);
    struct tm* tm_now = localtime(&now);
    int curMonth = tm_now->tm_mon + 1;
    int curYear  = tm_now->tm_year + 1900;
    double total = 0;
    for (auto& tx : transactions) {
        if (tx.type == TxType::WITHDRAWAL || tx.type == TxType::TRANSFER_OUT) {
            int y = std::stoi(tx.timestamp.substr(0, 4));
            int m = std::stoi(tx.timestamp.substr(5, 2));
            if (y == curYear && m == curMonth) total += tx.amount;
        }
    }
    return total;
}

void Account::displaySummary() const {
    std::cout << "  " << BOLD << accountID << RESET
              << "  " << CYAN << accountTypeStr(type) << RESET
              << "  " << currencyStr(currency)
              << "  Balance: " << BOLD << GREEN << "$"
              << std::fixed << std::setprecision(2) << balance << RESET
              << (frozen ? std::string(RED) + "  [FROZEN]" + RESET : "")
              << "\n";
}

void Account::displayFull() const {
    Utils::printSection("Account Details");
    std::cout << "  ID       : " << BOLD << accountID << RESET << "\n"
              << "  Type     : " << accountTypeStr(type) << "\n"
              << "  Currency : " << currencyStr(currency) << "\n"
              << "  Balance  : " << BOLD << GREEN << "$"
              << std::fixed << std::setprecision(2) << balance << RESET << "\n"
              << "  Frozen   : " << (frozen ? std::string(RED)+"Yes"+RESET
                                            : std::string(GREEN)+"No"+RESET) << "\n"
              << "  Created  : " << createdAt << "\n"
              << "  Monthly Spending: " << YELLOW << "$"
              << std::fixed << std::setprecision(2) << monthlySpending() << RESET << "\n";
    if (!coOwnerIDs.empty()) {
        std::cout << "  Co-owners: ";
        for (auto& co : coOwnerIDs) std::cout << co << " ";
        std::cout << "\n";
    }
    if (!virtualCards.empty()) {
        Utils::printSection("Virtual Cards");
        for (auto& vc : virtualCards) vc.display();
    }
}
