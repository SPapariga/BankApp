#pragma once
#include <string>

using namespace std;

class Account {
private:
	string accountNumber;
	string accountOwnerName;
	double balance;

public:
	virtual ~Account() = default;
	Account(const string& number, const string& owner, double initial = 0.0);
	double getBalance() const;
	bool deposit(double amount);
	virtual bool withdraw(double amount);
};