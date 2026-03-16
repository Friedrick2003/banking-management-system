#pragma once
#include "Currency.h"
#include <string>
#include <iostream>
#include <iomanip>

enum class TxType { DEPOSIT, WITHDRAWAL, TRANSFER_IN, TRANSFER_OUT, FEE };

struct Transaction {
    std::string txID;
    TxType      type;
    double      amount;
    Currency    currency;
    std::string description;
    std::string timestamp;
    double      balanceAfter;

    std::string typeStr() const {
        switch (type) {
            case TxType::DEPOSIT:      return "Deposit";
            case TxType::WITHDRAWAL:   return "Withdrawal";
            case TxType::TRANSFER_IN:  return "Transfer In";
            case TxType::TRANSFER_OUT: return "Transfer Out";
            case TxType::FEE:          return "Fee";
        }
        return "";
    }

    void display() const;
};
