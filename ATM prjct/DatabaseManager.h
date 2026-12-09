#pragma once
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>
#include <cppconn/prepared_statement.h>

#include <string>
#include <memory>

#include "SupportTicket.h"
#include "Transaction.h"


class BankAccount;
class User; // Forward declaration

class DatabaseManager {
private:
    sql::mysql::MySQL_Driver* driver;
    std::unique_ptr<sql::Connection> con;

public:
    DatabaseManager();
    bool connect(const std::string& host, const std::string& user, const std::string& password, const std::string& dbName);
    sql::Connection* getConnection();


    bool updateBalanceInDB(int accountId, int newBalance);
    User* authenticateAndLoadUser(const std::string& enteredNationalId, const std::string& enteredPin);
    bool updatePINInDB(int userId, const std::string& newPin);
    BankAccount* getAccountById(int accountId);


    bool insertSupportTicket(int userId, const std::string& category, int priority, const std::string& description);
    std::vector<SupportTicket> getOpenSupportTickets();
    std::vector<SupportTicket> getResolvedSupportTickets();
    bool resolveSupportTicket(int ticketId);


    bool insertTransaction(int userId, int accountId, const std::string& type, int amount);
    std::vector<Transaction> getUserTransactions(int userId);
    bool deleteUserTransactions(int userId);
};