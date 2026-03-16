#pragma once
#include <map>
#include <string>

enum class Currency { USD = 0, EUR, GBP, INR, JPY, CAD, AUD };

inline std::string currencyStr(Currency c) {
    switch (c) {
        case Currency::USD: return "USD";
        case Currency::EUR: return "EUR";
        case Currency::GBP: return "GBP";
        case Currency::INR: return "INR";
        case Currency::JPY: return "JPY";
        case Currency::CAD: return "CAD";
        case Currency::AUD: return "AUD";
    }
    return "USD";
}

// Exchange rates relative to USD
inline std::map<Currency, double> exchangeRates() {
    return {
        {Currency::USD, 1.00},
        {Currency::EUR, 0.92},
        {Currency::GBP, 0.79},
        {Currency::INR, 83.50},
        {Currency::JPY, 149.80},
        {Currency::CAD, 1.36},
        {Currency::AUD, 1.53},
    };
}

inline double convertCurrency(double amount, Currency from, Currency to) {
    auto rates = exchangeRates();
    double inUSD = amount / rates[from];
    return inUSD * rates[to];
}
