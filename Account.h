//Account base class
#pragma once
#include <iostream>
#include <string>
using namespace std;

class Account {
protected:
    int accountNumber;
    string name;
    double balance;

public:
    Account(int accNo, string n, double bal) 
        : accountNumber(accNo), name(n), balance(bal) {}

    virtual void deposit(double amount) {
        balance += amount;
    }

    virtual bool withdraw(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }

    virtual void showDetails() const {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance <<" Rupees" << endl;
    }

    int getAccNo() const { return accountNumber; }
    string getName() const { return name; }
    double getBalance() const { return balance; }

    virtual string getType() const = 0;  // Pure virtual
};
