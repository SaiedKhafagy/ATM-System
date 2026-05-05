# 🏧 ATM System (C++ Console Application)

## 📌 Overview

This project is a **console-based ATM simulation system** built using C++.
It demonstrates core programming concepts by simulating real banking operations such as account management, transactions, and security handling.

The system supports multiple accounts and provides a simple user interface through the terminal.

---

## ⚙️ Features

* 🔐 Secure login with PIN verification (3 attempts limit)
* 🔄 Change PIN functionality with validation
* 💰 Check account balance
* ➕ Deposit money
* ➖ Withdraw money with balance validation
* 🔁 Transfer money between accounts
* 🧾 Transaction history tracking
* 🏦 Support for multiple accounts (Main & Savings)

---

## 🧠 Concepts Used

* Object-based design using structured functions
* Pointers & references for efficient data handling
* Dynamic data storage using `vector`
* Input validation and control flow
* Modular code organization

---

## 🏗️ System Design

The system is divided into logical components:

* **Authentication System**

  * PIN verification
  * PIN update handling

* **Account Management**

  * Main Account
  * Savings Account

* **Transaction Operations**

  * Deposit / Withdraw / Transfer
  * Balance inquiry

* **History System**

  * Logs all user actions
  * Displays transaction history

---

## 🔁 Workflow

1. User enters correct PIN
2. Access is granted to the main menu
3. User selects an operation
4. System processes the request
5. Action is logged in transaction history
6. User returns to main menu

---

## 🖥️ Menu Options

```id="atm-menu"
1 - Check Balance  
2 - Deposit  
3 - Withdraw  
4 - Transfer Money  
5 - Change PIN  
6 - History  
7 - Exit  
```

---

## 🚀 How to Run

1. Compile the code:

```id="compile"
g++ main.cpp -o atm
```

2. Run the program:

```id="run"
./atm
```

---

## 📊 Example Scenario

* User logs in with correct PIN
* Deposits money into Main Account
* Transfers funds to Savings Account
* Checks transaction history

Output will reflect all actions with updated balances and logs.

---

## ⚠️ Limitations

* No persistent storage (data resets after program ends)
* No encryption for PIN (basic simulation only)
* Console-based UI only
* Limited input validation

---

## 💡 Possible Improvements

* Add file/database storage for saving user data
* Implement password/PIN encryption
* Build a graphical user interface (GUI)
* Support multiple users/accounts
* Add advanced validation and error handling

---

## 👨‍💻 Author

**Saied Khafagy**
Software Engineering Student — practicing core C++ and system design concepts.

---

## 🧠 Note

This project is designed for **learning purposes**, focusing on applying programming fundamentals and simulating real-world systems using C++.
