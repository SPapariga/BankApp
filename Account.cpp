#include "Account.h"

//Constructor 
Account::Account(const std::string& accountNumber,const std::string& owner, double initial)
	: accountNumber(accountNumber), accountOwnerName(owner), balance(initial) {
}

double Account::getBalance() const {
	return balance;
}

bool Account::deposit(double amount) {
	if (amount > 0) {
		balance += amount;
		return true;
	}
	return false;
}

bool Account::withdraw(double amount) {
	if (amount > 0 && amount <= balance) {
		balance -= amount;
		return true;
	}
	return false;
}
