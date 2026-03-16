#pragma once
#include "Transaction.h"
#include "VirtualCard.h"
#include "Currency.h"
#include <string>
#include <vector>

enum class AccountType { SAVINGS, CHECKING, JOINT };

inline std::string accountTypeStr(AccountType t) {
    switch (t) {
        case AccountType::SAVINGS:  return "Savings";
        case AccountType::CHECKING: return "Checking";
        case AccountType::JOINT:    return "Joint";
    }
    return "";
}

class Account {
public:
    std::string             accountID;
    std::string             ownerID;
    std::vector<std::string> coOwnerIDs;
    AccountType             type;
    Currency                currency;
    double                  balance;
    bool                    frozen;
    std::string             createdAt;
    std::vector<Transaction> transactions;
    std::vector<VirtualCard> virtualCards;

    Account() = default;
    Account(const std::string& owner, AccountType t, Currency c, double initialDeposit = 0.0);

    bool        deposit(double amount, const std::string& desc = "Deposit");
    bool        withdraw(double amount, const std::string& desc = "Withdrawal");
    void        addTransferIn(double amount, const std::string& fromAcc);
    void        addTransferOut(double amount, const std::string& toAcc);
    VirtualCard* issueVirtualCard(double limit);

    double      monthlySpending() const;
    void        displaySummary() const;
    void        displayFull() const;

private:
    void recordTransaction(TxType type, double amount, const std::string& desc);
};
