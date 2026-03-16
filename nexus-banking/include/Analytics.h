#pragma once
#include "Account.h"
#include <vector>
#include <string>
#include <unordered_map>

class Analytics {
public:
    static void displaySmartInsights(const std::vector<std::string>& accountIDs,
                                     const std::unordered_map<std::string, Account>& accounts);
    static void displayCurrencyTable();
    static void currencyConverter();
};
