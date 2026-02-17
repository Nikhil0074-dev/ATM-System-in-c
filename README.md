#  Enhanced ATM Interface System

A comprehensive ATM (Automated Teller Machine) system implemented in C with advanced banking features.

##  Features

### Core Banking Features
- **Account Creation** - Create new accounts with unique 8-digit account numbers and 4-digit PIN
- **Secure Login** - PIN-based authentication with attempt tracking
- **Check Balance** - View available account balance instantly
- **Deposit** - Deposit money with input validation
- **Withdraw** - Withdraw cash with daily limit tracking ($50,000/day)
- **Fund Transfer** - Transfer money between accounts securely

### Advanced Features
- **Mini Statement** - View last 10 transactions with date, type, amount, and balance
- **Change PIN** - Secure PIN change with old PIN verification
- **Transaction History** - Complete logging of all transactions
- **Account Lock** - Automatic lock after 3 incorrect PIN attempts
- **Daily Withdrawal Limit** - Configurable daily limit that resets every day
- **Admin Panel** - Full administrative control
- **Receipt Generation** - Text file receipts for all transactions
- **Interest Calculator** - Calculate monthly and annual interest (4% rate)
- **Multi-User Support** - Support for multiple accounts

##  Getting Started

### Prerequisites
- GCC compiler (or any C compiler)
- Windows/Linux/Mac OS

### Compilation & Running

```
bash
# Navigate to project directory
cd C:/Users/dell/Desktop/ATM_System

# Compile the program
gcc main.c -o atm

# Run the ATM system
./atm
```

### Default Admin Credentials
- **Admin ID:** admin
- **Password:** admin123

##  Project Structure

```
ATM_System/
├── main.c          # Main ATM system source code
├── accounts.dat    # Binary file storing account data
├── transactions.dat # Binary file storing transaction history
├── receipts/       # Directory for generated receipts
└── README.md       # This file
```

##  Usage Guide

### Main Menu Options
1. **Create New Account** - Register a new bank account
2. **Login to Existing Account** - Access existing account
3. **Admin Panel** - Administrative functions
4. **Exit** - Quit the application

### User Menu Options
1. Check Balance - View current balance
2. Deposit - Add money to account
3. Withdraw - Withdraw money (subject to daily limit)
4. Fund Transfer - Send money to another account
5. Mini Statement - View recent transactions
6. Change PIN - Update security PIN
7. Interest Calculator - Calculate interest earnings
8. Logout - Exit to main menu

### Admin Panel Options
1. View All Accounts - List all registered accounts
2. Delete Account - Remove an account
3. Unlock Account - Restore locked account access
4. View Total Bank Balance - See total funds in bank
5. View All Transactions - Audit all transactions

##  Data Storage

The system uses binary files for data persistence:
- `accounts.dat` - Stores account information (name, PIN, balance, status)
- `transactions.dat` - Stores complete transaction history
- `receipts/*.txt` - Individual transaction receipts

##  Validation Rules

- PIN must be exactly 4 digits
- Amount must be positive
- Cannot withdraw more than available balance
- Cannot exceed daily withdrawal limit ($50,000)
- Cannot transfer to same account
- Account locks after 3 failed PIN attempts

##  Technical Details

- **Language:** C
- **Data Storage:** Binary files (fread/fwrite)
- **Max Accounts:** 100
- **Max Transactions:** 1000
- **Daily Withdrawal Limit:** $50,000
- **Interest Rate:** 4% annual

##  Security Features

- PIN-based authentication
- Account lockout after failed attempts
- Input validation for all user inputs
- Separate admin credentials
- Transaction logging for audit trail

##  Sample Usage

```
==================================================
        WELCOME TO ENHANCED ATM SYSTEM
==================================================
   +-------------------------------------------+
   |              MAIN MENU                   |
   +-------------------------------------------+
   |  1. Create New Account                   |
   |  2. Login to Existing Account            |
   |  3. Admin Panel                          |
   |  4. Exit                                 |
   +-------------------------------------------+
==================================================
Enter your choice: 
```
