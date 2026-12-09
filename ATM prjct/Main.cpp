#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <limits>
#include "Config.h"
#include "SupportManager.h"
#include "DatabaseManager.h"
#include "User.h"
#include "Transaction.h"
#include "TransactionTree.h"
#include "MenuNavigator.h"

using namespace std;


//====================================================================================================================


User* checkPIN(DatabaseManager& db) {
    string enteredNationalId;
    string enteredPin;
    int attempts = 0;
    const int maxAttempts = 3;

    cout << "=================================\n";
    cout << "       WELCOME TO THE ATM        \n";
    cout << "=================================\n";

    while (attempts < maxAttempts) {
        cout << "Enter National ID: ";
        cin >> enteredNationalId;

        cout << "Enter PIN: ";
        cin >> enteredPin;

        if (!isValidPIN(enteredPin)) {
            attempts++;
            cout << "Invalid PIN format! PIN must be exactly 4 digits.\n";
            cout << "Attempts left: " << (maxAttempts - attempts) << "\n";
            cout << "---------------------------------\n";
            continue;
        }

        User* user = db.authenticateAndLoadUser(enteredNationalId, enteredPin);

        if (user != nullptr) {
            cout << "\nAuthentication successful!\n";
            return user;
        }

        attempts++;
        cout << "Attempts left: " << (maxAttempts - attempts) << "\n";
        cout << "---------------------------------\n";
    }

    cout << "Too many failed attempts. Card blocked / Session terminated.\n";
    return nullptr;
}



BankAccount* getOrLoadAccount(int accountId, DatabaseManager& db, unordered_map<int, BankAccount*>& cache) {
    auto it = cache.find(accountId);
    if (it != cache.end()) {
        cout << "[Cache Hit] Loaded account from Memory instantly!\n";
        return it->second;
    }

    cout << "[Cache Miss] Fetching account from Database...\n";
    BankAccount* acc = db.getAccountById(accountId);
    if (acc != nullptr) {
        cache[accountId] = acc;
    }
    return acc;
}



void History(DatabaseManager& db, int userId, vector<Transaction>& history) {
    if (history.empty()) {
        cout << "No Transaction yet.\n";
        cout << "-----------------------------------\n";
        return;
    }

    // 1. Build the tree and transfer transactions from the vector
    TransactionTree txTree;
    for (const auto& h : history) {
        txTree.insert(h);
    }

    // 2. BST-based filtering menu
    cout << "\n=== Transaction History Menu ===\n";
    cout << "1 - View All (Chronological - Default)\n";
    cout << "2 - View All Sorted by Amount (Low to High)\n";
    cout << "3 - View All Sorted by Amount (High to Low)\n";
    cout << "4 - Filter by Minimum Amount (>= X)\n";
    cout << "5 - Filter by Amount Range (Min to Max)\n";
    cout << "6 - Clear All History\n";
    cout << "-----------------------------------\n";
    cout << "Choose an option: ";
    int histChoice;
    cin >> histChoice;
    cout << "-----------------------------------\n";

    switch (histChoice) {
    case 1: {
        cout << "Transaction History (Time Order):\n";
        for (const auto& h : history) {
            if (h.type == "Deposit") {
                cout << " - Deposited " << h.amount << "$ on " << h.date << "\n";
            }
            else if (h.type == "StudentDeposit") {
                cout << " - StudentDeposit " << h.amount << "$ on " << h.date << "\n";
            }
            else if (h.type == "BusinessDeposit") {
                cout << " - BusinessDeposit " << h.amount << "$ on " << h.date << "\n";
            }
            else if (h.type == "Withdraw") {
                cout << " - Withdrawn " << h.amount << "$ on " << h.date << "\n";
            }
            else if (h.type == "SpecialWithdraw") {
                cout << " - SpecialWithdraw " << h.amount << "$ on " << h.date << "\n";
            }
            else if (h.type == "Transfer") {
                cout << " - Transferred " << h.amount << "$ on " << h.date << "\n";
            }
            else if (h.type == "CheckBalance") {
                cout << " - Checked balance: " << h.amount << "$ on " << h.date << "\n";
            }
            else if (h.type == "ChangePIN") {
                cout << " - PIN has been changed on " << h.date << "\n";
            }
        }
    } break;

    case 2:
        cout << "Transactions Sorted by Amount (Low to High):\n";
        txTree.printInOrder();
        break;

    case 3:
        cout << "Transactions Sorted by Amount (High to Low):\n";
        txTree.printReverseInOrder();
        break;

    case 4: {
        int minAmt;
        cout << "Enter Minimum Amount: ";
        cin >> minAmt;
        txTree.filterGreaterThan(minAmt);
    } break;

    case 5: {
        int minAmt, maxAmt;
        cout << "Enter Minimum Amount: ";
        cin >> minAmt;
        cout << "Enter Maximum Amount: ";
        cin >> maxAmt;
        txTree.filterRange(minAmt, maxAmt);
    } break;

    case 6: {
        string confirm;
        cout << "Are you sure you want to permanently delete all your transaction history? (yes/no): ";
        cin >> confirm;
        if (confirm == "yes" || confirm == "Yes" || confirm == "Y" || confirm == "y") {
            if (db.deleteUserTransactions(userId)) {
                history.clear();
                cout << "All transaction history has been cleared successfully!\n";
            }
            else {
                cout << "Failed to clear history due to a database error.\n";
            }
        }
        else {
            cout << "Operation cancelled.\n";
        }
    } break;

    default:
        cout << "Invalid choice! Showing default chronological history:\n";
        for (const auto& h : history) {
            cout << " - " << h.type << ": " << h.amount << "$ on " << h.date << "\n";
        }
        break;
    }
    cout << "-----------------------------------\n";
}



void returnToMenuMessage(string operation) {
    cout << "\n" << operation << " completed successfully!";
    cout << "\nReturning to Main Menu...\n";
    cout << "-----------------------------------" << endl;
}

//====================================================================================================================

// --- Main Program ---

int main() {
    DatabaseManager db;
    if (!db.connect(DB_HOST, DB_USER, DB_PASS, DB_NAME)) {
        return 1;
    }

    int amount = 0;
    string answer;
    int choice = 0;
    int toAccId = 0;
    unordered_map<int, BankAccount*> accountCache;
    vector<Transaction> history;

    cout << "               ATM" << endl;
    cout << "            ---------" << endl;

    User* currentUser = checkPIN(db);

    if (currentUser == nullptr) {
        cout << "Exiting application...\n";
        return 0;
    }

    cout << "                      " << endl;
    cout << "Welcome, " << currentUser->getName() << "!" << endl;
    cout << "----------------------" << endl;


    SupportManager supportManager;
    if (currentUser->isAdmin()) {
        supportManager.loadOpenTickets(db);
    }
    else {
        history = db.getUserTransactions(currentUser->getId());
    }
    ScreenState startScreen = currentUser->isAdmin() ? SCREEN_ADMIN_MENU : SCREEN_MAIN_MENU;
    MenuNavigator navigator(startScreen);


    // The loop directly tracks the top of the stack
    while (navigator.getCurrentScreen() != SCREEN_EXIT) {
        ScreenState current = navigator.getCurrentScreen();

        // ==========================================
        // 00.(Admin Panel)
        // ==========================================
        if (current == SCREEN_ADMIN_MENU) {
            cout << "\n=== Support Admin Panel ===" << endl;
            cout << "1 - Process Next Urgent Ticket (" << supportManager.getOpenTicketsCount() << " Open)" << endl;
            cout << "2 - View Resolved Tickets History" << endl;
            cout << "3 - Refresh Tickets from Database" << endl;
            cout << "4 - Exit" << endl;
            cout << "--------------------" << endl;
            cout << "Choose operation: ";
            cin >> choice;

            switch (choice) {
            case 1: navigator.navigateTo(SCREEN_ADMIN_PROCESS_NEXT); break;
            case 2: navigator.navigateTo(SCREEN_ADMIN_VIEW_RESOLVED); break;
            case 3: {
                supportManager.loadOpenTickets(db);
                cout << "\n[Sync] Queue refreshed! (" << supportManager.getOpenTicketsCount() << " open tickets loaded into Max Heap)\n";
                cout << "-----------------------------------\n";
            } break;
            case 4: {
                cout << "Goodbye, Admin!" << endl;
                cout << "-----------------------------------" << endl;
                navigator.navigateTo(SCREEN_EXIT);
            } break;
            default:
                cout << "Invalid choice" << endl;
                cout << "-----------------------------------" << endl;
                break;
            }
        }

        else if (current == SCREEN_ADMIN_PROCESS_NEXT) {
            supportManager.processNextUrgentTicket(db);
            navigator.undo();
        }

        else if (current == SCREEN_ADMIN_VIEW_RESOLVED) {
            supportManager.displayResolvedTickets(db);
            navigator.undo();
        }

        // ==========================================
        // 0. (Main Menu)
        // ==========================================
        else if (current == SCREEN_MAIN_MENU) {
            cout << "Main Menu:" << endl;
            cout << "1 - Check Balance" << endl;
            cout << "2 - Deposit" << endl;
            cout << "3 - Withdraw" << endl;
            cout << "4 - Transfer Money" << endl;
            cout << "5 - Change PIN" << endl;
            cout << "6 - History" << endl;
            cout << "7 - Report an Issue / Support" << endl;
            cout << "8 - Exit" << endl;
            if (navigator.canRedo()) {
                cout << "9 - Redo (Return to cancelled screen)" << endl;
            }
            cout << "--------------------" << endl;
            cout << "Choose operation: ";
            cin >> choice;

            switch (choice) {
            case 1: navigator.navigateTo(SCREEN_CHECK_BALANCE); break;
            case 2: navigator.navigateTo(SCREEN_DEPOSIT); break;
            case 3: navigator.navigateTo(SCREEN_WITHDRAW); break;
            case 4: navigator.navigateTo(SCREEN_TRANSFER_AMOUNT); break;
            case 5: navigator.navigateTo(SCREEN_CHANGE_PIN); break;
            case 6: navigator.navigateTo(SCREEN_HISTORY); break;
            case 7: navigator.navigateTo(SCREEN_REPORT_ISSUE); break;
            case 8: {
                cout << "Goodbye" << endl;
                cout << "-----------------------------------" << endl;
                navigator.navigateTo(SCREEN_EXIT);
            } break;
            case 9: {
                if (navigator.canRedo()) {
                    navigator.redo();
                    cout << "[Redo] Restoring previous screen...\n";
                    cout << "-----------------------------------\n";
                }
                else {
                    cout << "Invalid choice" << endl;
                    cout << "-----------------------------------" << endl;
                }
            } break;
            default:
                cout << "Invalid choice" << endl;
                cout << "-----------------------------------" << endl;
                break;
            }
        }

        // ==========================================
        // 1. (Check Balance)
        // ==========================================
        else if (current == SCREEN_CHECK_BALANCE) {
            cout << "Choose account:" << endl;
            BankAccount& acc = currentUser->chooseAccount();
            acc.checkBalance(db, history);
            returnToMenuMessage("Check Balance");
            navigator.resetToMain();
        }

        // ==========================================
        // 2. (Deposit)
        // ==========================================
        else if (current == SCREEN_DEPOSIT) {
            cout << "Enter amount (or 0 to Undo / Back): ";
            cin >> amount;

            if (amount <= 0) {
                navigator.undo();
                cout << "[Undo] Deposit cancelled. Returning to Main Menu...\n";
                cout << "-----------------------------------\n";
                continue;
            }

            cout << "Choose account:" << endl;
            BankAccount& acc = currentUser->chooseAccount();
            acc.deposit(db, amount, history);

            cout << "Show current balance? (yes/no): ";
            cin >> answer;
            if (answer == "yes" || answer == "Yes" || answer == "Y" || answer == "y") {
                acc.checkBalance(db, history);
            }
            returnToMenuMessage("Deposit");
            navigator.resetToMain();
        }

        // ==========================================
        // 3. (Withdraw)
        // ==========================================
        else if (current == SCREEN_WITHDRAW) {
            cout << "Enter amount (or 0 to Undo / Back): ";
            cin >> amount;

            if (amount <= 0) {
                navigator.undo();
                cout << "[Undo] Withdraw cancelled. Returning to Main Menu...\n";
                cout << "-----------------------------------\n";
                continue;
            }

            cout << "Choose account:" << endl;
            BankAccount& acc = currentUser->chooseAccount();
            acc.withdraw(db, amount, history);

            cout << "Show current balance? (yes/no): ";
            cin >> answer;
            if (answer == "yes" || answer == "Yes" || answer == "Y" || answer == "y") {
                acc.checkBalance(db, history);
            }
            returnToMenuMessage("Withdraw");
            navigator.resetToMain();
        }

        // ==========================================
        // 4. (Transfer Flow)
        // ==========================================
        else if (current == SCREEN_TRANSFER_AMOUNT) {
            cout << "Enter amount to transfer (or 0 to Undo / Back): ";
            cin >> amount;

            if (amount <= 0) {
                navigator.undo();
                cout << "[Undo] Transfer cancelled. Returning to Main Menu...\n";
                cout << "-----------------------------------\n";
                continue;
            }

            navigator.navigateTo(SCREEN_TRANSFER_SELECT_TYPE);
        }

        else if (current == SCREEN_TRANSFER_SELECT_TYPE) {
            cout << "Choose account to transfer to:\n";
            cout << "1 - One of my accounts\n";
            cout << "2 - Another Account (External Transfer)\n";
            cout << "0 - Back / Undo (Change Amount)\n";
            cout << "Choose option: ";
            cin >> choice;
            cout << "--------------------\n";

            if (choice == 0) {
                navigator.undo();
                cout << "[Undo] Returning to amount entry...\n";
                cout << "-----------------------------------\n";
                continue;
            }
            else if (choice == 1) {
                navigator.navigateTo(SCREEN_TRANSFER_MY_ACCOUNTS);
            }
            else if (choice == 2) {
                navigator.navigateTo(SCREEN_TRANSFER_EXTERNAL);
            }
            else {
                cout << "Invalid option selected!\n";
                cout << "-----------------------------------\n";
            }
        }

        else if (current == SCREEN_TRANSFER_MY_ACCOUNTS) {
            cout << "Choose account to transfer from:\n";
            BankAccount& fromAcc = currentUser->chooseAccount();

            cout << "Select destination account:\n";
            BankAccount& toAcc = currentUser->chooseAccount();

            if (fromAcc.getAccountId() == toAcc.getAccountId()) {
                cout << "Cannot transfer to the same account!\n";
                cout << "-----------------------------------\n";
                navigator.undo(); // Return to the account type selection screen
                continue;
            }

            fromAcc.transfer(db, toAcc, amount, history);
            returnToMenuMessage("Transfer");
            navigator.resetToMain();
        }

        else if (current == SCREEN_TRANSFER_EXTERNAL) {
            cout << "Enter Account ID to transfer to (or 0 to Undo / Back): ";
            cin >> toAccId;

            if (toAccId == 0) {
                navigator.undo(); // Return to the (1 - My accounts, 2 - External) screen
                cout << "[Undo] Returning to destination selection...\n";
                cout << "-----------------------------------\n";
                continue;
            }

            BankAccount* toAcc = getOrLoadAccount(toAccId, db, accountCache);

            if (toAcc == nullptr) {
                cout << "Transfer aborted: Account not found.\n";
                cout << "-----------------------------------\n";
                continue; // Stay on the current screen to enter a valid ID or press 0 to go back
            }

            cout << "Choose account to transfer from:\n";
            BankAccount& fromAcc = currentUser->chooseAccount();

            if (fromAcc.getAccountId() == toAcc->getAccountId()) {
                cout << "Cannot transfer to the same account!\n";
                cout << "-----------------------------------\n";
                navigator.undo();
                continue;
            }

            fromAcc.transfer(db, *toAcc, amount, history);
            returnToMenuMessage("Transfer");
            navigator.resetToMain();
        }

        // ==========================================
        // 5. (Change PIN)
        // ==========================================
        else if (current == SCREEN_CHANGE_PIN) {
            currentUser->changePIN(db, history);
            returnToMenuMessage("PIN change");
            navigator.resetToMain();
        }

        // ==========================================
        // 6. (History)
        // ==========================================
        else if (current == SCREEN_HISTORY) {
            History(db, currentUser->getId(), history);
            returnToMenuMessage("Viewing history");
            navigator.resetToMain();
        }

        // ==========================================
        // 7. (Report an Issue)
        // ==========================================
        else if (current == SCREEN_REPORT_ISSUE) {
            cout << "\n--- Report an Issue / Customer Support ---\n";
            cout << "Select Issue Category:\n";
            cout << "1 - Lost or Stolen Card [URGENT - Priority 3]\n";
            cout << "2 - Stuck Cash / Failed Transfer [MEDIUM - Priority 2]\n";
            cout << "3 - General Inquiry / Account Info [LOW - Priority 1]\n";
            cout << "0 - Back / Undo\n";
            cout << "Choose option: ";
            cin >> choice;

            if (choice == 0) {
                navigator.undo();
                cout << "[Undo] Ticket cancelled. Returning to Main Menu...\n";
                cout << "-----------------------------------\n";
                continue;
            }

            string category;
            int priority = 1;

            if (choice == 1) { category = "Lost / Stolen Card"; priority = 3; }
            else if (choice == 2) { category = "Stuck Cash / Failed Transfer"; priority = 2; }
            else if (choice == 3) { category = "General Inquiry"; priority = 1; }
            else {
                cout << "Invalid option! Try again.\n";
                cout << "-----------------------------------\n";
                continue;
            }

            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            string description;
            cout << "Describe your issue briefly: ";
            getline(cin, description);

            if (supportManager.createTicket(db, currentUser->getId(), category, priority, description)) {
                cout << "\n[Success] Your support ticket has been submitted!\n";
            }
            else {
                cout << "\n[Error] Could not submit ticket right now.\n";
            }

            returnToMenuMessage("Support Ticket");
            navigator.resetToMain();
            }
    }

    // Prevents Memory Leak
    for (auto& pair : accountCache) {
        delete pair.second;
    }
    accountCache.clear();

    delete currentUser;
    return 0;
}