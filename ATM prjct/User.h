#pragma once
#include <string>
#include <vector>
#include "BankAccount.h"

class DatabaseManager;

class User {
private:
    int id;
    std::string nationalId;
    std::string pin;
    std::string name;
    std::string role;
    std::vector<BankAccount*> accounts;

public:
    User(int i, const std::string& nid, std::string p, std::string n, std::string r = "customer");
    ~User();

    void addAccount(BankAccount* acc);
    BankAccount& chooseAccount();
    bool changePIN(DatabaseManager& db, std::vector<Transaction>& history);
    bool isAdmin() const { return role == "admin"; }

    int getId() const { return id; }
    std::string getNationalId() const { return nationalId; }
    std::string getPIN() const { return pin; }
    std::string getName() const { return name; }
};
