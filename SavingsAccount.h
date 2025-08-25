#pragma once
#include "Account.h"

class SavingsAccount : public Account {
private:
    double interestRate;
public:
    SavingsAccount(const std::string& number, const std::string& owner, double initial, double rate)
        : Account(number, owner, initial), interestRate(rate) {
    }

    void addInterest() {
        double interest = getBalance() * interestRate;
        deposit(interest);
    }
};