#include "BankAccount.h"
#include "DatabaseManager.h"
#include <iostream>

using namespace std;

BankAccount::BankAccount(int id, int uId, string n, int b, int limit)
    : accountId(id), userId(uId), name(n), balance(b), dailyLimit(limit), withdrawnToday(0) {
}

void BankAccount::checkBalance(DatabaseManager& db, vector<Transaction>& history) {
    cout << "Account ID: " << accountId << endl;
    cout << "Account: " << name << endl;
    cout << "Balance: " << balance << "$" << endl;
    cout << "Daily Limit: " << dailyLimit << "$ | Withdrawn Today: " << withdrawnToday << "$" << endl;
    cout << "-----------------------------------" << endl;
    history.emplace_back("CheckBalance", balance, getCurrentDateTime());
    db.insertTransaction(userId, accountId, "CheckBalance", balance);
}

void BankAccount::deposit(DatabaseManager& db, int amount, vector<Transaction>& history) {
    if (amount <= 0) {
        cout << "Invalid deposit amount!\n";
        return;
    }
    int newBalance = balance + amount;
    if (db.updateBalanceInDB(accountId, newBalance)) {
        balance = newBalance;
        cout << "Deposit successful! New Balance: " << balance << endl;
        history.emplace_back("Deposit", amount, getCurrentDateTime());
        db.insertTransaction(userId, accountId, "Deposit", amount);
    }
    else {
        cout << "Transaction failed due to database error.\n";
    }
}

void BankAccount::withdraw(DatabaseManager& db, int amount, vector<Transaction>& history) {
    if (amount <= 0) {
        cout << "Invalid amount\n-----------------------------------\n";
        return;
    }
    if (withdrawnToday + amount > dailyLimit) {
        cout << "Daily limit exceeded! Remaining limit today: " << (dailyLimit - withdrawnToday) << "$\n";
        cout << "-----------------------------------\n";
        return;
    }
    if (amount > balance) {
        cout << "Insufficient balance\n-----------------------------------\n";
        return;
    }

    int newBalance = balance - amount;
    if (db.updateBalanceInDB(accountId, newBalance)) {
        balance = newBalance;
        withdrawnToday += amount;
        cout << "Withdrawn: " << amount << "$\n";
        cout << "Remaining balance: " << balance << "$\n";
        cout << "Remaining daily limit: " << (dailyLimit - withdrawnToday) << "$\n";
        cout << "-----------------------------------\n";
        history.emplace_back("Withdraw", amount, getCurrentDateTime());
        db.insertTransaction(userId, accountId, "Withdraw", amount);
    }
    else {
        cout << "Transaction failed: Database could not be updated.\n-----------------------------------\n";
    }
}

void BankAccount::transfer(DatabaseManager& db, BankAccount& toAcc, int amount, vector<Transaction>& history) {
    if (&toAcc == this) {
        cout << "Cannot transfer to the same account!\n-----------------------------------\n";
        return;
    }
    if (amount <= 0 || amount > balance) {
        cout << "Invalid amount or Insufficient balance\n-----------------------------------\n";
        return;
    }

    int myNewBalance = balance - amount;
    int toAccNewBalance = toAcc.balance + amount;

    if (db.updateBalanceInDB(accountId, myNewBalance)) {
        if (db.updateBalanceInDB(toAcc.accountId, toAccNewBalance)) {
            balance = myNewBalance;
            toAcc.balance = toAccNewBalance;
            cout << "Transferred: " << amount << "$\n";
            cout << name << " balance: " << balance << "$\n";
            cout << toAcc.name << " balance: " << toAcc.balance << "$\n";
            cout << "-----------------------------------\n";
            history.emplace_back("Transfer", amount, getCurrentDateTime());
            db.insertTransaction(userId, accountId, "Transfer", amount);
        }
        else {
            db.updateBalanceInDB(accountId, balance);
            cout << "Transfer failed during recipient credit. Rolled back.\n-----------------------------------\n";
        }
    }
    else {
        cout << "Transfer failed: Database update error.\n-----------------------------------\n";
    }
}

void BusinessAccount::deposit(DatabaseManager& db, int amount, vector<Transaction>& history) {
    if (amount <= 0) {
        cout << "Invalid deposit amount!\n-----------------------------------\n";
        return;
    }
    int fee = 10;
    int netAmount = amount - fee;
    int newBalance = balance + netAmount;

    if (db.updateBalanceInDB(accountId, newBalance)) {
        balance = newBalance;
        cout << "Business deposit: " << amount << "$ (Fee: " << fee << "$)\nNew balance: " << balance << "$\n";
        cout << "-----------------------------------\n";
        history.emplace_back("BusinessDeposit", amount, getCurrentDateTime());
        db.insertTransaction(userId, accountId, "BusinessDeposit", amount);
    }
    else {
        cout << "Transaction failed: Database update error.\n-----------------------------------\n";
    }
}

void StudentAccount::deposit(DatabaseManager& db, int amount, vector<Transaction>& history) {
    if (amount <= 0) {
        cout << "Invalid deposit amount!\n-----------------------------------\n";
        return;
    }
    int bonus = 5;
    int netAmount = amount + bonus;
    int newBalance = balance + netAmount;

    if (db.updateBalanceInDB(accountId, newBalance)) {
        balance = newBalance;
        cout << "Student deposit: " << amount << "$ + Bonus: " << bonus << "$\nNew balance: " << balance << "$\n";
        cout << "-----------------------------------\n";
        history.emplace_back("StudentDeposit", amount, getCurrentDateTime());
        db.insertTransaction(userId, accountId, "StudentDeposit", amount);
    }
    else {
        cout << "Transaction failed: Database update error.\n-----------------------------------\n";
    }
}

void SpecialAccount::withdraw(DatabaseManager& db, int amount, vector<Transaction>& history) {
    if (amount <= 0) {
        cout << "Invalid amount\n-----------------------------------\n";
        return;
    }
    if (withdrawnToday + amount > dailyLimit) {
        cout << "Daily limit exceeded! Remaining limit today: " << (dailyLimit - withdrawnToday) << "$\n";
        cout << "-----------------------------------\n";
        return;
    }

    int newBalance = balance - amount;
    if (db.updateBalanceInDB(accountId, newBalance)) {
        balance = newBalance;
        withdrawnToday += amount;
        cout << "Special withdraw: " << amount << "$ (Overdraft allowed)\nRemaining balance: " << balance << "$\n";
        cout << "Remaining daily limit: " << (dailyLimit - withdrawnToday) << "$\n";
        cout << "-----------------------------------\n";
        history.emplace_back("SpecialWithdraw", amount, getCurrentDateTime());
        db.insertTransaction(userId, accountId, "SpecialWithdraw", amount);
    }
    else {
        cout << "Transaction failed: Database update error.\n-----------------------------------\n";
    }
}