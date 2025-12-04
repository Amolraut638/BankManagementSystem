#pragma once
#include <vector>
#include <fstream>
#include <algorithm>
#include "SavingsAccount.h"
#include "CurrentAccount.h"

class BankSystem {
private:
    vector<Account*> accounts;
    int nextAccountNumber = 1001;   // Auto-generated starting account number

public:
    BankSystem() {}

    int generateAccountNumber() {
        return nextAccountNumber++;
    }

    void addAccount(Account* acc) {
        accounts.push_back(acc);
    }

    Account* findAccount(int accNo) {
        for (auto acc : accounts)
            if (acc->getAccNo() == accNo)
                return acc;
        return nullptr;
    }

    // ⭐ NEW DELETE FUNCTION
    bool deleteAccount(int accNo) {
        for (auto it = accounts.begin(); it != accounts.end(); ++it) {
            if ((*it)->getAccNo() == accNo) {
                delete *it;                   // free memory
                accounts.erase(it);           // remove from vector
                return true;
            }
        }
        return false;
    }

    // Save all accounts to file
    void saveData() {
        ofstream out("bankdata.txt");

        if (!out.is_open()) {
            cout << "Error creating bankdata.txt\n";
            return;
        }

        // Write nextAccountNumber also
        out << nextAccountNumber << endl;

        for (auto acc : accounts) {
            out << acc->getType() << " "
                << acc->getAccNo() << " "
                << acc->getName() << " "
                << acc->getBalance() << endl;
        }

        out.close();
        cout << "Data saved to bankdata.txt\n";
    }

    // Load accounts when program starts
    void loadData() {
        ifstream in("bankdata.txt");
        if (!in) return;

        string type, name;
        int accNo;
        double balance;

        // Read nextAccountNumber from top of file
        in >> nextAccountNumber;

        while (in >> type >> accNo >> name >> balance) {
            if (type == "Savings")
                accounts.push_back(new SavingsAccount(accNo, name, balance));
            else
                accounts.push_back(new CurrentAccount(accNo, name, balance));
        }

        in.close();
    }
};
