#include "../include/Transaction.h"
#include <iostream>
#include <iomanip>

void Transaction::display() const {
    bool isCredit = (type == TxType::DEPOSIT || type == TxType::TRANSFER_IN);
    const char* color  = isCredit ? "\033[32m" : "\033[31m";
    const char* symbol = isCredit ? "+" : "-";
    const char* reset  = "\033[0m";
    const char* dim    = "\033[2m";

    std::cout << "  " << dim << timestamp << reset
              << "  " << std::setw(14) << std::left << typeStr()
              << "  " << color << symbol
              << std::fixed << std::setprecision(2) << amount
              << " " << currencyStr(currency) << reset
              << "  " << dim << description << reset << "\n";
}
