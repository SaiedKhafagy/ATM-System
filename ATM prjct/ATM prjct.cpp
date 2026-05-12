#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Accounts {
private:
    string name;
    int balance;

public:
    Accounts(string n, int b) : name(n), balance(b) {}

    void checkBalance(vector<string>& history) {
        cout << "Your balance is: " << balance << "$" << endl;
        cout << "-----------------------------------" << endl;
        history.push_back("Checked " + name + " balance: " + to_string(balance) + "$");
    }

    void deposit(int amount, vector<string>& history) {
        if (amount <= 0) {
            cout << "Invalid amount" << endl;
            cout << "-----------------------------------" << endl;
            return;
        }
        balance += amount;
        cout << "Deposited: " << amount << "$" << endl;
        cout << "-----------------------------------" << endl;
        history.push_back("Deposited " + to_string(amount) + "$" + " to " + name);
    }

    void withdraw(int amount, vector<string>& history) {
        if (amount <= 0) {
            cout << "Invalid amount" << endl;
            cout << "-----------------------------------" << endl;
            return;
        }
        if (amount > balance) {
            cout << "Insufficient balance" << endl;
            cout << "-----------------------------------" << endl;
        }
        else {
            balance -= amount;
            cout << "Withdrawn: " << amount << "$" << endl;
            cout << "-----------------------------------" << endl;
            history.push_back("Withdrawn " + to_string(amount) + "$" + " from " + name);
        }
    }

    void transfer(Accounts& toAcc, int amount, vector<string>& history) {
        if (&toAcc == this) {
            cout << "Cannot transfer to the same account!" << endl;
            cout << "-----------------------------------" << endl;
            return;
        }
        if (amount <= 0) {
            cout << "Invalid amount" << endl;
            cout << "-----------------------------------" << endl;
            return;
        }
        if (amount > balance) {
            cout << "Insufficient balance" << endl;
            cout << "-----------------------------------" << endl;
        }
        else {
            balance -= amount;
            toAcc.balance += amount;
            cout << "Transferred: " << amount << "$" << endl;
            cout << name << " balance: " << balance << "$" << endl;
            cout << toAcc.name << " balance: " << toAcc.balance << "$" << endl;
            cout << "-----------------------------------" << endl;
            history.push_back("Transferred " + to_string(amount) + "$" + " from " + name + " to " + toAcc.name);
        }
    }

    int getBalance() { return balance; }
    string getName() { return name; }
};

//====================================================================================================================

class User {
private:
    int pin;
    string name;
    vector<Accounts> accounts;

public:
    User(int p, string n, string type = "normal") : pin(p), name(n) {
        if (type == "normal") {
            accounts.push_back(Accounts("Main Account", 1000));
            accounts.push_back(Accounts("Savings Account", 500));
        }
        else if (type == "special") {
            accounts.push_back(Accounts("Investment Account", 5000));
            accounts.push_back(Accounts("Charity Account", 200));
        }
        else if (type == "business") {
            accounts.push_back(Accounts("Business Checking", 10000));
            accounts.push_back(Accounts("Business Savings", 20000));
        }
        else if (type == "student") {
            accounts.push_back(Accounts("Student Account", 300));
            accounts.push_back(Accounts("Scholarship Account", 1000));
        }
    }

    int getPIN() const { return pin; }
    string getName() const { return name; }

    Accounts& chooseAccount() {
        for (int i = 0; i < accounts.size(); i++) {
            cout << i + 1 << " - " << accounts[i].getName() << endl;
        }
        int accChoice;
        cin >> accChoice;
        return accounts[accChoice - 1];
    }

    bool changePIN(vector<string>& history) {
        int enteredOldPin;
        int attempts = 0;
        const int maxAttempts = 3;

        while (attempts < maxAttempts) {
            cout << "Enter the old PIN: ";
            cin >> enteredOldPin;

            if (enteredOldPin == pin) {
                cout << "Enter new PIN: ";
                cin >> pin;
                cout << "PIN changed successfully" << endl;
                cout << "-----------------------------------" << endl;
                history.push_back("PIN has been changed.");
                return true;
            }
            else {
                attempts++;
                cout << "Wrong old PIN. Attempts left: " << (maxAttempts - attempts) << endl;
                cout << "-----------------------------------" << endl;
            }
        }
        cout << "Too many wrong attempts. PIN not changed." << endl;
        cout << "-----------------------------------" << endl;
        return false;
    }
};
//====================================================================================================================
// Global Functions

User* checkPIN(vector<User>& users) {
    int enteredPin;
    int attempts = 0;
    const int maxAttempts = 3;

    while (attempts < maxAttempts) {
        cout << "Enter your PIN: ";
        cin >> enteredPin;

        for (auto& u : users) {
            if (u.getPIN() == enteredPin) {
                cout << "Access granted!" << endl;
                cout << "-----------------------------------" << endl;
                return &u;
            }
        }

        attempts++;
        cout << "Invalid PIN. Attempts left: " << (maxAttempts - attempts) << endl;
        cout << "-----------------------------------" << endl;
    }

    cout << "Too many wrong attempts. Exiting..." << endl;
    cout << "-----------------------------------" << endl;
    return nullptr;
}



void History(vector<string>& history) {
    if (history.empty()) {
        cout << "No Transaction yet." << endl;
        return;
    }
    cout << "Transaction History: " << endl;
    cout << "-----------------------------------" << endl;
    for (string h : history) {
        cout << "- " << h << endl;
    }
    cout << "-----------------------------------" << endl;
}

void returnToMenuMessage(string operation) {
    cout << "\n" << operation << " completed successfully!";
    cout << "\nReturning to Main Menu...\n";
    cout << "-----------------------------------" << endl;
}

//====================================================================================================================

// --- Main Program ---
int main() {
    int amount = 0;
    string answer;
    int choice;
    vector<User> users;
    users.push_back(User(0000, "Saied", "normal"));
    users.push_back(User(9999, "Ahmed", "special"));
    users.push_back(User(1234, "Company X", "business"));
    users.push_back(User(5678, "Mohamed", "student"));
    vector<string> history;

    cout << "   ATM" << endl;
    cout << "---------" << endl;

    User* currentUser = checkPIN(users);
    if (currentUser == nullptr) return 0;

    cout << "Welcome, " << currentUser->getName() << "!" << endl;
    cout << "----------------------" << endl;

    do {
        cout << "Main Menu:" << endl;
        cout << "1 - Check Balance" << endl;
        cout << "2 - Deposit" << endl;
        cout << "3 - Withdraw" << endl;
        cout << "4 - Transfer Money" << endl;
        cout << "5 - Change PIN" << endl;
        cout << "6 - History" << endl;
        cout << "7 - Exit" << endl;
        cout << "--------------------" << endl;
        cout << "Choose operation: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            cout << "Choose account:" << endl;
            Accounts& acc = currentUser->chooseAccount();
            acc.checkBalance(history);
            returnToMenuMessage("Check Balance");
        } break;

        case 2: {
            cout << "Enter amount: ";
            cin >> amount;
            cout << "Choose account:" << endl;
            Accounts& acc = currentUser->chooseAccount();
            acc.deposit(amount, history);

            cout << "Show current balance? (yes/no): ";
            cin >> answer;
            if (answer == "yes" || answer == "Yes" || answer == "Y" || answer == "y") {
                acc.checkBalance(history);
            }
            returnToMenuMessage("Deposit");
        } break;

        case 3: {
            cout << "Enter amount: ";
            cin >> amount;
            cout << "Choose account:" << endl;
            Accounts& acc = currentUser->chooseAccount();
            acc.withdraw(amount, history);

            cout << "Show current balance? (yes/no): ";
            cin >> answer;
            if (answer == "yes" || answer == "Yes" || answer == "Y" || answer == "y") {
                acc.checkBalance(history);
            }
            returnToMenuMessage("Withdraw");
        } break;

        case 4: {
            cout << "Enter amount: ";
            cin >> amount;
            cout << "Choose account to transfer from:" << endl;
            Accounts& fromAcc = currentUser->chooseAccount();
            cout << "Choose account to transfer to:" << endl;
            Accounts& toAcc = currentUser->chooseAccount();
            fromAcc.transfer(toAcc, amount, history);
            returnToMenuMessage("Transfer");
        } break;

        case 5: {
            currentUser->changePIN(history);
            returnToMenuMessage("PIN change");
        } break;

        case 6: {
            History(history);
            returnToMenuMessage("Viewing history");
        } break;

        case 7: {
            cout << "Goodbye" << endl;
            cout << "-----------------------------------" << endl;
        } break;

        default:
            cout << "Invalid choice" << endl;
            cout << "-----------------------------------" << endl;
        }
    } while (choice != 7);

    return 0;
}