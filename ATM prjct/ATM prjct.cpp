#include <iostream>
#include <string>
#include <vector>
using namespace std;

// --- PIN Functions ---
bool checkPIN(int pin) {
    int enteredPin;
    int attempts = 0;
    const int maxAttempts = 3;

    while (attempts < maxAttempts) {
        cout << "Enter your PIN: ";
        cin >> enteredPin;

        if (enteredPin == pin) {
            cout << "Access granted" << endl;
            cout << "-----------------------------------" << endl;
            return true;
        }
        else {
            attempts++;
            cout << "Invalid PIN. Attempts left: " << (maxAttempts - attempts) << endl;
            cout << "-----------------------------------" << endl;
        }
    }
    cout << "Too many wrong attempts. Exiting..." << endl;
    cout << "-----------------------------------" << endl;
    return false;
}

bool changePIN(int& pin, vector<string>& history) {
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

// --- Account Functions ---
int& chooseAccount(int& mainBalance, int& savingsBalance, string& AccName) {
    int accChoice;
    cout << "1 - Main Account" << endl;
    cout << "2 - Savings Account" << endl;
    cin >> accChoice;

    if (accChoice == 1) {
        AccName = "Main Account";
        return mainBalance;
    }
    else if (accChoice == 2) {
        AccName = "Savings Account";
        return savingsBalance;
    }
    else {
        cout << "Invalid choice, defaulting to Main Account." << endl;
        cout << "-----------------------------------" << endl;
        return mainBalance;
    }
}

void checkBalance(int& balance, vector<string>& history, string& AccName) {
    cout << "Your balance is: " << balance << "$" << endl;
    cout << "-----------------------------------" << endl;
    history.push_back("Checked " + AccName + " balance: " + to_string(balance) + "$");
}

void deposit(int& balance, int amount, vector<string>& history, string& AccName) {
    if (amount <= 0) {
        cout << "Invalid amount" << endl;
        cout << "-----------------------------------" << endl;
        return;
    }
    balance += amount;
    cout << "Deposited: " << amount << "$" << endl;
    cout << "-----------------------------------" << endl;
    history.push_back("Deposited " + to_string(amount) + "$" + " to " + AccName);
}

void withdraw(int& balance, int amount, vector<string>& history, string& AccName) {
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
        history.push_back("Withdrawn " + to_string(amount) + "$" + " from " + AccName);
    }
}

void transfer(int& fromAcc, int& toAcc, int amount, int& mainBalance, int& savingsBalance,
    vector<string>& history, string FromAccName, string ToAccName) {
    if (&fromAcc == &toAcc) {
        cout << "Cannot transfer to the same account!" << endl;
        cout << "-----------------------------------" << endl;
        return;
    }
    if (amount <= 0) {
        cout << "Invalid amount" << endl;
        cout << "-----------------------------------" << endl;
        return;
    }
    if (amount > fromAcc) {
        cout << "Insufficient balance" << endl;
        cout << "-----------------------------------" << endl;
    }
    else {
        fromAcc -= amount;
        toAcc += amount;
        cout << "Transferred: " << amount << "$" << endl;
        cout << "The Main account balance: " << mainBalance << "$" << endl;
        cout << "The Savings account balance: " << savingsBalance << "$" << endl;
        cout << "-----------------------------------" << endl;
        history.push_back("Transferred " + to_string(amount) + "$" + " from " + FromAccName + " to " + ToAccName);
    }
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

// --- Main Program ---
int main() {
    int mainBalance = 1000;
    int savingsBalance = 500;
    int amount = 0;
    string answer;
    int choice;
    int pin = 0000;
    vector<string> history;
    string AccName, FromAccName, ToAccName;

    cout << "   ATM" << endl;
    cout << "---------" << endl;

    if (!checkPIN(pin)) return 0;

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
            int& acc = chooseAccount(mainBalance, savingsBalance, AccName);
            checkBalance(acc, history, AccName);
            returnToMenuMessage("Check Balance");
        } break;

        case 2: {
            cout << "Enter amount: ";
            cin >> amount;
            cout << "Choose account:" << endl;
            int& acc = chooseAccount(mainBalance, savingsBalance, AccName);
            deposit(acc, amount, history, AccName);

            cout << "Show current balance? (yes/no): ";
            cin >> answer;
            if (answer == "yes" || answer == "Yes" || answer == "Y" || answer == "y") {
                checkBalance(acc, history, AccName);
            }
            returnToMenuMessage("Deposit");
        } break;

        case 3: {
            cout << "Enter amount: ";
            cin >> amount;
            cout << "Choose account:" << endl;
            int& acc = chooseAccount(mainBalance, savingsBalance, AccName);
            withdraw(acc, amount, history, AccName);

            cout << "Show current balance? (yes/no): ";
            cin >> answer;
            if (answer == "yes" || answer == "Yes" || answer == "Y" || answer == "y") {
                checkBalance(acc, history, AccName);
            }
            returnToMenuMessage("Withdraw");
        } break;

        case 4: {
            cout << "Enter amount: ";
            cin >> amount;
            cout << "Choose account to transfer from:" << endl;
            int& fromAcc = chooseAccount(mainBalance, savingsBalance, FromAccName);
            cout << "Choose account to transfer to:" << endl;
            int& toAcc = chooseAccount(mainBalance, savingsBalance, ToAccName);
            transfer(fromAcc, toAcc, amount, mainBalance, savingsBalance, history, FromAccName, ToAccName);
            returnToMenuMessage("Transfer");
        } break;

        case 5: {
            changePIN(pin, history);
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