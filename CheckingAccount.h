#pragma once
#include "Account.h"

class CheckingAccount : public Account {
public:
    CheckingAccount(const std::string& number, const std::string& owner, double initial)
        : Account(number, owner, initial) {
    }

    bool withdraw(double amount) {
        if (amount <= getBalance() + 100) {
            return Account::withdraw(amount);
        }
        return false;
    }
};
