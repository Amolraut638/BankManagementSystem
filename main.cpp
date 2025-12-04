#include <iostream>
#include "BankSystem.h"
using namespace std;

int main() {
    BankSystem bank;
    bank.loadData();

    int choice;
    while (true) {
        cout << "\n===== BANK MENU =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Show Account\n";
        cout << "5. Delete Account\n";  
        cout << "6. Save & Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int type;
            string name;
            double bal;

            cout << "1. Savings\n2. Current\nChoose type: ";
            cin >> type;

            // ⭐ AUTO-GENERATE ACCOUNT NUMBER
            int accNo = bank.generateAccountNumber();

            cout << "Generated Account Number: " << accNo << endl;

            cout << "Enter Name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter Initial Balance: ";
            cin >> bal;

            if (type == 1)
                bank.addAccount(new SavingsAccount(accNo, name, bal));
            else
                bank.addAccount(new CurrentAccount(accNo, name, bal));

            cout << "Account created successfully!\n";
        }

        else if (choice == 2) {
            int accNo;
            double amt;
            cout << "Enter Account Number: ";
            cin >> accNo;

            Account* acc = bank.findAccount(accNo);
            if (acc) {
                cout << "Amount to deposit: ";
                cin >> amt;
                acc->deposit(amt);
                cout << "Amount deposited!\n";
            } else {
                cout << "Account not found.\n";
            }
        }

        else if (choice == 3) {
            int accNo;
            double amt;
            cout << "Enter Account Number: ";
            cin >> accNo;

            Account* acc = bank.findAccount(accNo);
            if (acc) {
                cout << "Amount to withdraw: ";
                cin >> amt;
                if (acc->withdraw(amt))
                    cout << "Withdrawal successful!\n";
                else
                    cout << "Insufficient balance.\n";
            } else {
                cout << "Account not found.\n";
            }
        }

        else if (choice == 4) {
            int accNo;
            cout << "Enter Account Number: ";
            cin >> accNo;

            Account* acc = bank.findAccount(accNo);
            if (acc)
                acc->showDetails();
            else
                cout << "Account not found.\n";
        }

        // ⭐ DELETE ACCOUNT OPTION
        else if (choice == 5) {
            int accNo;
            cout << "Enter Account Number to delete: ";
            cin >> accNo;

            if (bank.deleteAccount(accNo))
                cout << "Account deleted successfully!\n";
            else
                cout << "Account not found.\n";
        }

        else if (choice == 6) {
            bank.saveData();
            cout << "Exiting...\n";
            break;
        }

        else {
            cout << "Invalid choice! Try again.\n";
        }
    }
}
