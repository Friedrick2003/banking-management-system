#include "../include/Analytics.h"
#include "../include/Utils.h"
#include "../include/Currency.h"
#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <algorithm>

void Analytics::displaySmartInsights(
    const std::vector<std::string>& accountIDs,
    const std::unordered_map<std::string, Account>& accounts)
{
    Utils::printSection("Smart Analytics -- AI-Powered Insights");

    double totalBalance = 0, totalSpent = 0, totalDeposited = 0;
    for (auto& id : accountIDs) {
        auto it = accounts.find(id);
        if (it == accounts.end()) continue;
        const Account& acc = it->second;
        totalBalance   += acc.balance;
        totalSpent     += acc.monthlySpending();
        for (auto& tx : acc.transactions)
            if (tx.type == TxType::DEPOSIT) totalDeposited += tx.amount;
    }

    std::cout << "\n  " << BOLD << "Portfolio Overview\n" << RESET
              << "  Total Balance  : " << BOLD << GREEN << "$"
              << std::fixed << std::setprecision(2) << totalBalance << RESET << "\n"
              << "  Monthly Spend  : " << YELLOW << "$"
              << std::fixed << std::setprecision(2) << totalSpent   << RESET << "\n"
              << "  Total Deposited: $"
              << std::fixed << std::setprecision(2) << totalDeposited << "\n";

    Utils::printSection("Spending Breakdown (This Month)");
    for (auto& id : accountIDs) {
        auto it = accounts.find(id);
        if (it == accounts.end()) continue;
        double spent = it->second.monthlySpending();
        int bars = totalSpent > 0 ? (int)(spent / totalSpent * 30) : 0;
        std::cout << "  " << id << "  ["
                  << GREEN << std::string(bars, '#') << RESET
                  << std::string(30 - bars, '-') << "]  $"
                  << std::fixed << std::setprecision(2) << spent << "\n";
    }

    Utils::printSection("Recommendation");
    if (totalBalance == 0)
        Utils::printInfo("Make your first deposit to get started!");
    else if (totalSpent > totalBalance * 0.5)
        Utils::printInfo("You've spent over 50% of your balance. Consider saving more.");
    else
        Utils::printSuccess("Great spending habits this month! You're on track.");
}

void Analytics::displayCurrencyTable() {
    Utils::printSection("Live Exchange Rates (vs USD)");
    std::cout << "\n  " << BOLD << std::setw(8) << "Code"
              << std::setw(18) << "Rate (1 USD)" << RESET << "\n"
              << "  " << std::string(28, '-') << "\n";
    for (auto& [cur, rate] : exchangeRates())
        std::cout << "  " << std::setw(8) << currencyStr(cur)
                  << std::setw(18) << std::fixed << std::setprecision(4) << rate << "\n";
}

void Analytics::currencyConverter() {
    std::cout << "\n  Convert? [y/n]: "; char ch; std::cin >> ch;
    if (ch != 'y' && ch != 'Y') return;
    double amount; int from, to;
    std::cout << "  Amount : "; std::cin >> amount;
    std::cout << "  From [1=USD 2=EUR 3=GBP 4=INR 5=JPY 6=CAD 7=AUD]: "; std::cin >> from;
    std::cout << "  To   [1=USD 2=EUR 3=GBP 4=INR 5=JPY 6=CAD 7=AUD]: "; std::cin >> to;
    if (from < 1 || from > 7 || to < 1 || to > 7) { Utils::printError("Invalid selection."); return; }
    Currency cf = static_cast<Currency>(from - 1);
    Currency ct = static_cast<Currency>(to   - 1);
    double result = convertCurrency(amount, cf, ct);
    Utils::printSuccess(std::to_string(amount) + " " + currencyStr(cf) +
                        " = " + std::to_string(result) + " " + currencyStr(ct));
}
