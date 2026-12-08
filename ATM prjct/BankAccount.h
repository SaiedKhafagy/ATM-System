#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Transaction.h"

// Forward Declaration (To Prevent Circular Dependency)
class DatabaseManager;

class BankAccount {
protected:
    int accountId;
    std::string name;
    int balance;
    int dailyLimit;
    int withdrawnToday;

public:
    BankAccount(int id, std::string n, int b, int limit = 5000);
    virtual ~BankAccount() {}

    virtual void checkBalance(std::vector<Transaction>& history);
    virtual void deposit(DatabaseManager& db, int amount, std::vector<Transaction>& history);
    virtual void withdraw(DatabaseManager& db, int amount, std::vector<Transaction>& history);
    virtual void transfer(DatabaseManager& db, BankAccount& toAcc, int amount, std::vector<Transaction>& history);

    int getAccountId() const { return accountId; }
    std::string getName() const { return name; }
    int getBalance() const { return balance; }
    int getDailyLimit() const { return dailyLimit; }
};

class BusinessAccount : public BankAccount {
public:
    BusinessAccount(int i, std::string n, int b) : BankAccount(i, n, b, 50000) {}
    void deposit(DatabaseManager& db, int amount, std::vector<Transaction>& history) override;
};

class StudentAccount : public BankAccount {
public:
    StudentAccount(int i, std::string n, int b) : BankAccount(i, n, b, 2000) {}
    void deposit(DatabaseManager& db, int amount, std::vector<Transaction>& history) override;
};

class SpecialAccount : public BankAccount {
public:
    SpecialAccount(int i, std::string n, int b) : BankAccount(i, n, b, 25000) {}
    void withdraw(DatabaseManager& db, int amount, std::vector<Transaction>& history) override;
};
