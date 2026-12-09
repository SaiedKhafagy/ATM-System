#include "DatabaseManager.h"
#include "User.h"
#include "BankAccount.h"
#include <iostream>

using namespace std;

DatabaseManager::DatabaseManager() : driver(nullptr), con(nullptr) {}

bool DatabaseManager::connect(const string& host, const string& user, const string& password, const string& dbName) {
    try {
        driver = sql::mysql::get_mysql_driver_instance();
        con.reset(driver->connect(host, user, password));
        con->setSchema(dbName);
        cout << "========================================\n Connected to MySQL Successfully! \n========================================\n";
        return true;
    }
    catch (sql::SQLException& e) {
        cout << "Database Connection Failed! Error: " << e.what() << endl;
        return false;
    }
}

sql::Connection* DatabaseManager::getConnection() {
    return con.get();
}

bool DatabaseManager::updateBalanceInDB(int accountId, int newBalance) {
    try {
        unique_ptr<sql::PreparedStatement> stmt(
            con->prepareStatement("UPDATE bank_accounts SET balance = ? WHERE account_id = ?")
        );
        stmt->setInt(1, newBalance);
        stmt->setInt(2, accountId);
        stmt->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        cout << "Database Balance Update Error: " << e.what() << endl;
        return false;
    }
}

User* DatabaseManager::authenticateAndLoadUser(const string& enteredNationalId, const string& enteredPin) {
    try {
        unique_ptr<sql::PreparedStatement> userStmt(
            con->prepareStatement("SELECT user_id, national_id, user_name, pin, role FROM Users WHERE national_id = ? AND pin = ?")
        );
        userStmt->setString(1, enteredNationalId);
        userStmt->setString(2, enteredPin);

        unique_ptr<sql::ResultSet> userRes(userStmt->executeQuery());
        if (!userRes->next()) {
            cout << "Invalid National ID or PIN!\n";
            return nullptr;
        }

        int userId = userRes->getInt("user_id");
        string nationalId = userRes->getString("national_id");
        string user_name = userRes->getString("user_name");
        string pin = userRes->getString("pin");
        string role = userRes->getString("role");

        User* loggedInUser = new User(userId, nationalId, pin, user_name, role);

        unique_ptr<sql::PreparedStatement> accStmt(
            con->prepareStatement("SELECT account_id, user_id, account_name, account_type, balance FROM bank_accounts WHERE user_id = ?")
        );
        accStmt->setInt(1, userId);
        unique_ptr<sql::ResultSet> accRes(accStmt->executeQuery());

        while (accRes->next()) {
            int accId = accRes->getInt("account_id");
            string accName = accRes->getString("account_name");
            string accType = accRes->getString("account_type");
            int balance = static_cast<int>(accRes->getDouble("balance"));

            if (accType == "business") loggedInUser->addAccount(new BusinessAccount(accId, userId, accName, balance));
            else if (accType == "student") loggedInUser->addAccount(new StudentAccount(accId, userId, accName, balance));
            else if (accType == "special") loggedInUser->addAccount(new SpecialAccount(accId, userId, accName, balance));
            else loggedInUser->addAccount(new BankAccount(accId, userId, accName, balance));
        }

        cout << "Loaded user and accounts successfully!\n";
        return loggedInUser;
    }
    catch (sql::SQLException& e) {
        cout << "Database Query Error: " << e.what() << endl;
        return nullptr;
    }
}

BankAccount* DatabaseManager::getAccountById(int accountId) {
    try {
        unique_ptr<sql::PreparedStatement> pstmt(
            con->prepareStatement("SELECT account_id, user_id, account_name, account_type, balance FROM bank_accounts WHERE account_id = ?")
        );
        pstmt->setInt(1, accountId);

        unique_ptr<sql::ResultSet> res(pstmt->executeQuery());

        if (!res->next()) {
            std::cout << "Account with ID " << accountId << " not found!\n";
            return nullptr;
        }

        int accId = res->getInt("account_id");
        int ownerUserId = res->getInt("user_id");
        string accName = res->getString("account_name");
        string accType = res->getString("account_type");
        int balance = static_cast<int>(res->getDouble("balance"));

        if (accType == "business") {
            return new BusinessAccount(accId, ownerUserId, accName, balance);
        }
        else if (accType == "student") {
            return new StudentAccount(accId, ownerUserId, accName, balance);
        }
        else if (accType == "special") {
            return new SpecialAccount(accId, ownerUserId, accName, balance);
        }
        else {
            return new BankAccount(accId, ownerUserId, accName, balance);
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "Database Query Error: " << e.what() << std::endl;
        return nullptr;
    }
}

bool DatabaseManager::updatePINInDB(int userId, const string& newPin) {
    try {
        unique_ptr<sql::PreparedStatement> stmt(
            con->prepareStatement("UPDATE Users SET pin = ? WHERE user_id = ?")
        );
        stmt->setString(1, newPin);
        stmt->setInt(2, userId);
        stmt->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        cout << "Database Error: " << e.what() << endl;
        return false;
    }
}

bool DatabaseManager::insertSupportTicket(int userId, const std::string& category, int priority, const std::string& description) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            con->prepareStatement("INSERT INTO support_tickets (user_id, category, priority_level, descriptionn, statuss) VALUES (?, ?, ?, ?, 'OPEN')")
        );
        pstmt->setInt(1, userId);
        pstmt->setString(2, category);
        pstmt->setInt(3, priority);
        pstmt->setString(4, description);
        pstmt->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        std::cerr << "[DB Error] Insert ticket failed: " << e.what() << std::endl;
        return false;
    }
}

vector<SupportTicket> DatabaseManager::getOpenSupportTickets() {
    vector<SupportTicket> tickets;
    try {
        unique_ptr<sql::Statement> stmt(con->createStatement());
        unique_ptr<sql::ResultSet> res(
            stmt->executeQuery("SELECT ticket_id, user_id, category, priority_level, descriptionn, statuss FROM support_tickets WHERE statuss = 'OPEN'")
        );

        while (res->next()) {
            SupportTicket ticket;
            ticket.ticketId = res->getInt("ticket_id");
            ticket.userId = res->getInt("user_id");
            ticket.category = res->getString("category");
            ticket.priorityLevel = res->getInt("priority_level");
            ticket.description = res->getString("descriptionn");
            ticket.status = res->getString("statuss");

            tickets.push_back(ticket);
        }
    }
    catch (sql::SQLException& e) {
        cerr << "[DB Error] Fetch open tickets failed: " << e.what() << endl;
    }
    return tickets;
}

vector<SupportTicket> DatabaseManager::getResolvedSupportTickets() {
    vector<SupportTicket> tickets;
    try {
        unique_ptr<sql::Statement> stmt(con->createStatement());
        unique_ptr<sql::ResultSet> res(
            stmt->executeQuery("SELECT ticket_id, user_id, category, priority_level, descriptionn, statuss FROM support_tickets WHERE statuss = 'RESOLVED' ORDER BY ticket_id DESC")
        );

        while (res->next()) {
            SupportTicket ticket;
            ticket.ticketId = res->getInt("ticket_id");
            ticket.userId = res->getInt("user_id");
            ticket.category = res->getString("category");
            ticket.priorityLevel = res->getInt("priority_level");
            ticket.description = res->getString("descriptionn");
            ticket.status = res->getString("statuss");

            tickets.push_back(ticket);
        }
    }
    catch (sql::SQLException& e) {
        cerr << "[DB Error] Fetch resolved tickets failed: " << e.what() << endl;
    }
    return tickets;
}

bool DatabaseManager::resolveSupportTicket(int ticketId) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            con->prepareStatement("UPDATE support_tickets SET statuss = 'RESOLVED' WHERE ticket_id = ?")
        );
        pstmt->setInt(1, ticketId);
        pstmt->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        std::cerr << "[DB Error] Resolve ticket failed: " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::insertTransaction(int userId, int accountId, const std::string& type, int amount) {
    try {
        unique_ptr<sql::PreparedStatement> pstmt(
            con->prepareStatement("INSERT INTO Transactions (user_id, account_id, transaction_type, amount) VALUES (?, ?, ?, ?)")
        );

        pstmt->setInt(1, userId);

        if (accountId <= 0) {
            pstmt->setNull(2, sql::DataType::INTEGER);
        }
        else {
            pstmt->setInt(2, accountId);
        }

        pstmt->setString(3, type);
        pstmt->setDouble(4, static_cast<double>(amount));
        pstmt->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        cerr << "[DB Error] Insert transaction failed: " << e.what() << endl;
        return false;
    }
}

vector<Transaction> DatabaseManager::getUserTransactions(int userId) {
    vector<Transaction> history;
    try {
        unique_ptr<sql::PreparedStatement> pstmt(
            con->prepareStatement(
                "SELECT transaction_type, amount, DATE_FORMAT(transaction_date, '%d/%m/%Y %H:%i') AS formatted_date "
                "FROM Transactions "
                "WHERE user_id = ? "
                "ORDER BY transaction_id ASC"
            )
        );
        pstmt->setInt(1, userId);

        unique_ptr<sql::ResultSet> res(pstmt->executeQuery());
        while (res->next()) {
            string type = res->getString("transaction_type");
            int amount = static_cast<int>(res->getDouble("amount"));
            string date = res->getString("formatted_date");

            history.emplace_back(type, amount, date);
        }
    }
    catch (sql::SQLException& e) {
        cerr << "[DB Error] Fetch user transactions failed: " << e.what() << endl;
    }
    return history;
}

bool DatabaseManager::deleteUserTransactions(int userId) {
    try {
        unique_ptr<sql::PreparedStatement> pstmt(
            con->prepareStatement("DELETE FROM Transactions WHERE user_id = ?")
        );
        pstmt->setInt(1, userId);
        pstmt->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        cerr << "[DB Error] Delete user transactions failed: " << e.what() << endl;
        return false;
    }
}