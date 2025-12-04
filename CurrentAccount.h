#pragma once
#include "Account.h"

class CurrentAccount : public Account {
public:
    CurrentAccount(int accNo, string name, double balance)
        : Account(accNo, name, balance) {}

    string getType() const override {
        return "Current";
    }
};
