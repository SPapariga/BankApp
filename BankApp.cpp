#include <iostream>
#include <vector>
#include <limits>
#include "Account.h"
#include "SavingsAccount.h"
#include "CheckingAccount.h"
using namespace std;

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static void listAccounts(const vector<Account*>& accounts) {
    cout << "\n--- Accounts ---\n";
    for (size_t i = 0; i < accounts.size(); ++i) {
        cout << i << ") Balance: " << accounts[i]->getBalance() << "€";
        if (dynamic_cast<SavingsAccount*>(accounts[i])) cout << " [Savings]";
        else if (dynamic_cast<CheckingAccount*>(accounts[i])) cout << " [Checking]";
        cout << "\n";
    }
}

int main() {
    vector<Account*> accounts;
    accounts.push_back(new SavingsAccount("GR123", "Stefania", 200.0, 0.05));
    accounts.push_back(new CheckingAccount("GR456", "Maria", 100.0));

    int choice = -1;
    do {
        cout << "\n=== Bank Menu ===\n"
            << "1) List accounts\n"
            << "2) Deposit\n"
            << "3) Withdraw\n"
            << "4) Add interest (Savings only)\n"
            << "0) Exit\n"
            << "Choice: ";
        if (!(cin >> choice)) { 
            clearInput(); 
            continue; 
        }

        if (choice == 1) {
            listAccounts(accounts);
        }
        else if (choice == 2) {
            listAccounts(accounts);
            cout << "Select account index: ";
            size_t idx; 
            if (!(cin >> idx) || idx >= accounts.size()) 
            { 
                clearInput(); 
                cout << "Invalid.\n"; 
                continue; 
            }
            cout << "Amount to deposit: ";
            double amount; 
            if (!(cin >> amount)) { 
                clearInput(); 
                cout << "Invalid.\n"; continue; 
            }
            if (accounts[idx]->deposit(amount))
                cout << "OK. New balance: " << accounts[idx]->getBalance() << "€\n";
            else
                cout << "Deposit failed.\n";
        }
        else if (choice == 3) {
            listAccounts(accounts);
            cout << "Select account index: ";
            size_t idx; 
            if (!(cin >> idx) || idx >= accounts.size()) 
            { 
                clearInput(); 
                cout << "Invalid.\n"; 
                continue; 
            }
            cout << "Amount to withdraw: ";
            double amount; 
            if (!(cin >> amount)) { 
                clearInput(); 
                cout << "Invalid.\n"; 
                continue; 
            }
            if (accounts[idx]->withdraw(amount))
                cout << "OK. New balance: " << accounts[idx]->getBalance() << "€\n";
            else
                cout << "Withdraw failed (insufficient funds or rule).\n";
        }
        else if (choice == 4) {
            listAccounts(accounts);
            cout << "Select account index (Savings): ";
            size_t idx; 
            if (!(cin >> idx) || idx >= accounts.size()) { 
                clearInput(); 
                cout << "Invalid.\n"; 
                continue; 
            }
            if (auto* sa = dynamic_cast<SavingsAccount*>(accounts[idx])) {
                sa->addInterest();
                cout << "Interest added. New balance: " << sa->getBalance() << "€\n";
            }
            else {
                cout << "Selected account is not Savings.\n";
            }
        }
    } while (choice != 0);

    // cleanup
    for (Account* acc : accounts) delete acc;
    cout << "Bye!\n";
    return 0;
}
