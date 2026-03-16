/*
 * Nexus Banking — Unit Tests
 * Compile: g++ -std=c++17 -Iinclude tests/test_runner.cpp src/Account.cpp
 *              src/User.cpp src/Transaction.cpp src/VirtualCard.cpp -o build/tests
 * Run    : ./build/tests
 */

#include "../include/Account.h"
#include "../include/User.h"
#include "../include/Utils.h"
#include <iostream>
#include <cassert>
#include <string>

int passed = 0, failed = 0;

void test(const std::string& name, bool condition) {
    if (condition) {
        std::cout << GREEN << "  [PASS] " << RESET << name << "\n";
        ++passed;
    } else {
        std::cout << RED << "  [FAIL] " << RESET << name << "\n";
        ++failed;
    }
}

// ── Account Tests ─────────────────────────────────────────
void testAccount() {
    Utils::printSection("Account Tests");

    Account acc("USR001", AccountType::SAVINGS, Currency::USD, 1000.0);
    test("Initial deposit sets balance",       acc.balance == 1000.0);
    test("AccountID generated",                !acc.accountID.empty());
    test("Not frozen by default",              !acc.frozen);
    test("One transaction recorded",           acc.transactions.size() == 1);

    // Deposit
    acc.deposit(500.0, "Test deposit");
    test("Deposit increases balance",          acc.balance == 1500.0);
    test("Transaction count after deposit",    acc.transactions.size() == 2);

    // Withdraw
    bool ok = acc.withdraw(200.0, "Test withdraw");
    test("Withdraw returns true on success",   ok);
    test("Withdraw decreases balance",         acc.balance == 1300.0);

    // Over-withdraw
    bool fail = acc.withdraw(9999.0, "Over-withdraw");
    test("Over-withdraw returns false",        !fail);
    test("Balance unchanged after fail",       acc.balance == 1300.0);

    // Freeze
    acc.frozen = true;
    bool frozenWithdraw = acc.withdraw(100.0, "Frozen withdraw");
    test("Cannot withdraw from frozen account", !frozenWithdraw);
    acc.frozen = false;

    // Transfer
    Account acc2("USR002", AccountType::CHECKING, Currency::USD);
    acc.addTransferOut(300.0, acc2.accountID);
    acc2.addTransferIn(300.0, acc.accountID);
    test("Transfer out reduces balance",       acc.balance  == 1000.0);
    test("Transfer in increases balance",      acc2.balance == 300.0);

    // Virtual card
    VirtualCard* vc = acc.issueVirtualCard(500.0);
    test("Virtual card issued",                vc != nullptr);
    test("Virtual card active",                vc->active);
    test("Virtual card limit correct",         vc->spendingLimit == 500.0);
    test("Card number not empty",              !vc->cardNumber.empty());
}

// ── User Tests ────────────────────────────────────────────
void testUser() {
    Utils::printSection("User Tests");

    User u("Alice Smith", "alice@test.com", "+1-111-2222", "securepin");
    test("UserID generated",                   !u.userID.empty());
    test("Name stored correctly",              u.name == "Alice Smith");
    test("Not locked by default",              !u.locked);
    test("Not admin by default",               !u.isAdmin);
    test("Correct PIN verifies",               u.verifyPIN("securepin"));
    test("Wrong PIN rejected",                 !u.verifyPIN("wrongpin"));

    u.changePIN("newpin123");
    test("PIN change works",                   u.verifyPIN("newpin123"));
    test("Old PIN rejected after change",      !u.verifyPIN("securepin"));

    User admin("Admin", "admin@test.com", "+0-000", "adminpass", true);
    test("Admin flag set",                     admin.isAdmin);
}

// ── Currency Tests ────────────────────────────────────────
void testCurrency() {
    Utils::printSection("Currency Tests");

    double usd = 100.0;
    double eur = convertCurrency(usd, Currency::USD, Currency::EUR);
    test("USD->EUR conversion positive",       eur > 0);
    test("USD->EUR less than USD",             eur < usd);

    double backToUSD = convertCurrency(eur, Currency::EUR, Currency::USD);
    test("Round-trip EUR->USD approx equal",   std::abs(backToUSD - usd) < 0.01);

    double inr = convertCurrency(1.0, Currency::USD, Currency::INR);
    test("1 USD > 1 INR",                      inr > 1.0);
}

// ── Utils Tests ───────────────────────────────────────────
void testUtils() {
    Utils::printSection("Utils Tests");

    std::string id1 = Utils::generateID("ACC");
    std::string id2 = Utils::generateID("ACC");
    test("IDs start with prefix",              id1.substr(0,3) == "ACC");
    test("IDs are unique",                     id1 != id2);

    std::string ts = Utils::currentTimestamp();
    test("Timestamp not empty",                !ts.empty());
    test("Timestamp length correct",           ts.size() == 19);

    std::string h1 = Utils::hashPIN("1234");
    std::string h2 = Utils::hashPIN("1234");
    std::string h3 = Utils::hashPIN("5678");
    test("Same PIN produces same hash",        h1 == h2);
    test("Different PINs produce diff hashes", h1 != h3);

    std::string card = Utils::generateCardNumber();
    test("Card number length 19",              card.size() == 19); // "XXXX XXXX XXXX XXXX"
}

// ── Main ──────────────────────────────────────────────────
int main() {
    Utils::printHeader();
    std::cout << CYAN << "  Running Test Suite\n" << RESET;

    testUtils();
    testCurrency();
    testUser();
    testAccount();

    std::cout << "\n  " << std::string(44, '=') << "\n";
    std::cout << "  Results: "
              << GREEN << passed << " passed" << RESET << "  "
              << (failed > 0 ? std::string(RED) : std::string(DIM))
              << failed << " failed" << RESET << "\n";
    std::cout << "  " << std::string(44, '=') << "\n\n";

    return failed == 0 ? 0 : 1;
}
