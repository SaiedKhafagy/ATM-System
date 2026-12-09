#include "User.h"
#include "DatabaseManager.h"
#include <iostream>

using namespace std;

User::User(int i, const string& nid, string p, string n, string r)
    : id(i), nationalId(nid), pin(p), name(n), role(r) {
}

User::~User() {
    for (auto acc : accounts) {
        delete acc;
    }
}

void User::addAccount(BankAccount* acc) {
    accounts.emplace_back(acc);
}

BankAccount& User::chooseAccount() {
    for (size_t i = 0; i < accounts.size(); i++) {
        cout << i + 1 << " - " << accounts[i]->getName()
            << " [Account ID / No: " << accounts[i]->getAccountId() << "]" << endl;
    }
    int accChoice;
    cin >> accChoice;
    cout << "--------------------" << endl;
    return *accounts[accChoice - 1];
}

bool User::changePIN(DatabaseManager& db, vector<Transaction>& history) {
    string enteredOldPin;
    string newPin;
    int attempts = 0;
    const int maxAttempts = 3;

    while (attempts < maxAttempts) {
        cout << "Enter the old PIN: ";
        cin >> enteredOldPin;

        if (enteredOldPin == pin) {
            while (true) {
                cout << "Enter new 4-digit PIN: ";
                cin >> newPin;
                if (isValidPIN(newPin)) break;
                cout << "Invalid PIN! It must contain exactly 4 digits.\n";
            }

            if (db.updatePINInDB(id, newPin)) {
                pin = newPin;
                cout << "PIN changed and saved to database successfully!\n-----------------------------------\n";
                history.emplace_back("ChangePIN", 0, getCurrentDateTime());
                db.insertTransaction(id, -1, "ChangePIN", 0);
                return true;
            }
            else {
                cout << "Failed to update PIN in database.\n-----------------------------------\n";
                return false;
            }
        }
        else {
            attempts++;
            cout << "Wrong old PIN. Attempts left: " << (maxAttempts - attempts) << "\n-----------------------------------\n";
        }
    }
    cout << "Too many wrong attempts. PIN not changed.\n-----------------------------------\n";
    return false;
}