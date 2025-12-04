#pragma once
#include "Account.h"

class SavingsAccount : public Account {
public:
    SavingsAccount(int accNo, string name, double balance)
        : Account(accNo, name, balance) {}

    string getType() const override {
        return "Savings";
    }
};
