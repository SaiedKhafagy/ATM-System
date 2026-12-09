# 🏧 ATM & Banking Management System (C++ & MySQL)

## 📌 Overview

A database-backed ATM and Banking Management System developed using **C++ and MySQL**.

The project simulates real-world banking operations while demonstrating practical applications of **Object-Oriented Programming (OOP), Data Structures, and Database Management Systems**.

The system supports multiple account types, customer and administrator roles, persistent transaction history, internal and external money transfers, and a priority-based customer support system.

It also implements custom data structures and modular components to manage transaction history, account caching, and application navigation efficiently.

---

## ⚙️ Features

### 🔐 Authentication & User Management
- Login using National ID and a 4-digit PIN.
- Maximum of 3 failed login attempts.
- Automatic role detection (Customer / Admin).
- Change PIN functionality with old PIN verification.
- New PIN validation (exactly 4 numeric digits).

### 💳 Banking Operations
- Check account balance and daily withdrawal limits.
- Deposit money with database synchronization.
- Withdraw money with balance and daily limit validation.
- Transfer money between personal accounts.
- Transfer money to external users' accounts.
- Support for multiple accounts per customer.

### 🏦 Multiple Account Types (OOP & Polymorphism)

The system supports four account types, each with specialized behavior:

| Account Type | Specialized Behavior | Daily Withdrawal Limit |
|---|---|---:|
| Normal Account | Standard banking operations | $5,000 |
| Business Account | $10 deposit fee | $50,000 |
| Student Account | $5 deposit bonus | $2,000 |
| Special Account | Allows overdrafts | $25,000 |

Inheritance and method overriding are used to implement account-specific banking operations.

### 🔄 Account Caching
- Uses `std::unordered_map` to cache external account objects.
- Reduces repeated database queries when accessing previously retrieved accounts.
- Provides average O(1) account lookup through the Hash Map.

### 📊 Transaction History (BST-Powered)

- Persistent transaction history stored in MySQL.
- Automatically retrieves the customer's transaction history after login.
- Displays transactions in chronological order.
- Sorts transactions by amount (Low-to-High / High-to-Low).
- Filters transactions by minimum amount (`>= X`).
- Filters transactions within a custom amount range.
- Allows customers to permanently clear their transaction history.

A custom Binary Search Tree (BST) is used to organize transactions by amount and perform sorting and filtering operations.

### 🧭 Navigation System (Stack-Based)

Implements a screen navigation system using two stacks:

- **Back / Undo:** Returns to the previously visited screen.
- **Redo:** Restores a previously cancelled screen.
- **Navigation History:** Maintains screen transitions throughout the application.
- **Navigation Reset:** Returns to the main menu after completing an operation.

### 🎫 Customer Support System (Priority-Based)

Customers can report banking issues through a dedicated support system.

**Supported Issue Categories:**

| Priority | Level | Issue Category |
|---|---|---|
| 🔴 3 | High (Urgent) | Lost / Stolen Card |
| 🟡 2 | Medium | Stuck Cash / Failed Transfer |
| 🟢 1 | Low | General Inquiry |

**Admin Panel:**
- View the number of open support tickets.
- Process the most urgent ticket first.
- Automatically prioritize tickets based on urgency.
- Process older tickets first when priorities are equal.
- Mark tickets as resolved.
- View resolved support tickets.
- Refresh open tickets from MySQL.

The system uses `std::priority_queue` (Max Heap) to manage support tickets efficiently.

---

## 🧠 Concepts & Data Structures Used

### Object-Oriented Programming
- Encapsulation
- Inheritance
- Polymorphism
- Abstraction
- Virtual Functions and Method Overriding

### Data Structures

| Data Structure | Implementation | Purpose |
|---|---|---|
| Hash Map | `std::unordered_map` | External account caching |
| Binary Search Tree | Custom `TransactionTree` | Transaction sorting and filtering |
| Dual Stacks | `MenuNavigator` | Back / Redo navigation |
| Max Heap | `std::priority_queue` | Priority-based support ticket processing |
| Dynamic Array | `std::vector` | In-memory transaction history |

### Additional Concepts
- Smart Pointers (`std::unique_ptr`)
- RAII and Memory Management
- Recursive Algorithms and Tree Traversal
- Prepared Statements
- SQL Database Integration
- Modular Programming
- Separation of Concerns

---

## 🗄️ Database Management (MySQL)

The system uses MySQL for persistent data storage.

### Database Tables

| Table | Description |
|---|---|
| `Users` | Stores user information, National IDs, PINs, and roles. |
| `bank_accounts` | Stores account information, ownership, account types, and balances. |
| `Transactions` | Stores customer transaction records and timestamps. |
| `support_tickets` | Stores reported issues, priority levels, descriptions, and statuses. |

### Database Relationships
- One user can own multiple bank accounts.
- Each bank account belongs to one user.
- One user can have multiple transaction records.
- Each transaction is associated with a user and optionally a bank account.
- One user can submit multiple support tickets.

Foreign Key constraints are used to maintain relationships and referential integrity.

### Database ERD

![ATM Database ERD](ATM_EER_Diag.png)

---

## 🏗️ Project Structure

```text
ATM-System/
│
├── Main.cpp
│
├── DatabaseManager.h
├── DatabaseManager.cpp
│
├── User.h
├── User.cpp
│
├── BankAccount.h
├── BankAccount.cpp
│
├── Transaction.h
│
├── TransactionTree.h
├── TransactionTree.cpp
│
├── MenuNavigator.h
├── MenuNavigator.cpp
│
├── SupportTicket.h
│
├── SupportManager.h
├── SupportManager.cpp
│
├── ATM_DB.sql
├── (ATM) insert_data.sql
│
└── ATM_EER_Diag.png
```

### Main Components

- **Main.cpp:** Application entry point, authentication, customer interface, and admin interface.
- **DatabaseManager:** Handles MySQL connections, authentication, account operations, transaction records, and support tickets.
- **User:** Manages customer information, account ownership, and PIN changes.
- **BankAccount:** Implements core banking operations and specialized account behaviors.
- **Transaction:** Represents transaction records.
- **TransactionTree:** Implements the custom BST for transaction sorting and filtering.
- **MenuNavigator:** Manages screen navigation using dual stacks.
- **SupportTicket:** Represents customer support tickets and defines priority comparison.
- **SupportManager:** Handles ticket creation, prioritization, processing, and resolution.

---

## 🛠️ Technologies & Tools

- **Language:** C++
- **Database:** MySQL
- **Database Connector:** MySQL Connector/C++
- **Standard Library:** C++ STL
- **Data Structures:** BST, Max Heap, Stack, Hash Map, Vector
- **Memory Management:** Smart Pointers and RAII
- **Database Queries:** SQL and Prepared Statements

---

## 🚀 Database Setup

The project includes SQL scripts for database creation and sample data insertion.

1. Open MySQL Workbench.
2. Execute `ATM_DB.sql` to create the database and its tables.
3. Execute `(ATM) insert_data.sql` to insert sample users, accounts, and initial data.
4. Build and run the C++ application.

---

## 🎯 Project Objectives

The main objective of this project is to apply fundamental Computer Science concepts to a practical software application.

It demonstrates how Object-Oriented Programming, Data Structures, and Database Management Systems can be integrated to build a modular banking system with persistent data storage and multiple user roles.

---

## 👨‍💻 Author

**Saied Khafagy**  
Software Engineering Student
