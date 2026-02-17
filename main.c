/*
 * Enhanced ATM Interface System in C
 * ================================
 * Features:
 * - Account Creation, Login, Balance Check
 * - Deposit, Withdraw, Fund Transfer
 * - Mini Statement, Change PIN
 * - Transaction History, Account Lock
 * - Daily Withdrawal Limit, Admin Panel
 * - Receipt Generation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_NAME_LEN 50
#define MAX_PIN_LEN 5
#define ACCOUNTS_FILE "accounts.dat"
#define TRANSACTIONS_FILE "transactions.dat"
#define RECEIPTS_DIR "receipts"
#define MAX_PIN_ATTEMPTS 3
#define DAILY_WITHDRAWAL_LIMIT 50000.0

// Structure definitions
typedef struct {
    char accountNumber[10];
    char name[MAX_NAME_LEN];
    char pin[MAX_PIN_LEN];
    double balance;
    int locked;
    int failedAttempts;
    char createdAt[30];
    double dailyWithdrawal;
    char lastWithdrawalDate[20];
    float interestRate;
} Account;

typedef struct {
    char accountNumber[10];
    char timestamp[30];
    char type[20];
    double amount;
    double balanceAfter;
} Transaction;

// Global variables
Account accounts[MAX_ACCOUNTS];
int accountCount = 0;
Transaction transactions[MAX_TRANSACTIONS];
int transactionCount = 0;

// Function prototypes
void ensureFilesExist();
void loadAccounts();
void saveAccounts();
void loadTransactions();
void saveTransactions();
void generateAccountNumber(char *accNum);
int validatePin(const char *pin);
int validateAmount(double amount);
void getCurrentTimestamp(char *buffer);
void getDateOnly(char *buffer);
void createAccount();
int authenticate(char *accountNumber);
char* login();
void checkBalance(char *accountNumber);
void deposit(char *accountNumber);
void withdraw(char *accountNumber);
void fundTransfer(char *accountNumber);
void logTransaction(char *accountNumber, const char *type, double amount, double balanceAfter);
void getTransactionHistory(char *accountNumber, int limit);
void miniStatement(char *accountNumber);
void changePin(char *accountNumber);
void generateReceipt(char *accountNumber, const char *transType, double amount, double balanceAfter, const char *additionalInfo);
void calculateInterest(char *accountNumber);
int adminLogin();
void adminPanel();
void viewAllAccounts();
void deleteAccount();
void unlockAccount();
void viewTotalBalance();
void viewAllTransactions();
void userMenu(char *accountNumber);
void mainMenu();

// Ensure required files exist
void ensureFilesExist() {
    FILE *fp;
    
    fp = fopen(ACCOUNTS_FILE, "ab");
    if (fp) fclose(fp);
    
    fp = fopen(TRANSACTIONS_FILE, "ab");
    if (fp) fclose(fp);
    
    #ifdef _WIN32
    system("mkdir receipts >nul 2>&1");
    #else
    system("mkdir -p receipts");
    #endif
}

// Load accounts from file
void loadAccounts() {
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (!fp) {
        accountCount = 0;
        return;
    }
    accountCount = fread(accounts, sizeof(Account), MAX_ACCOUNTS, fp);
    fclose(fp);
}

// Save accounts to file
void saveAccounts() {
    FILE *fp = fopen(ACCOUNTS_FILE, "wb");
    if (!fp) {
        printf("Error saving accounts!\n");
        return;
    }
    fwrite(accounts, sizeof(Account), accountCount, fp);
    fclose(fp);
}

// Load transactions from file
void loadTransactions() {
    FILE *fp = fopen(TRANSACTIONS_FILE, "rb");
    if (!fp) {
        transactionCount = 0;
        return;
    }
    transactionCount = fread(transactions, sizeof(Transaction), MAX_TRANSACTIONS, fp);
    fclose(fp);
}

// Save transactions to file
void saveTransactions() {
    FILE *fp = fopen(TRANSACTIONS_FILE, "wb");
    if (!fp) {
        printf("Error saving transactions!\n");
        return;
    }
    fwrite(transactions, sizeof(Transaction), transactionCount, fp);
    fclose(fp);
}

// Generate unique account number
void generateAccountNumber(char *accNum) {
    int unique;
    do {
        unique = 1;
        sprintf(accNum, "%08d", rand() % 100000000);
        for (int i = 0; i < accountCount; i++) {
            if (strcmp(accounts[i].accountNumber, accNum) == 0) {
                unique = 0;
                break;
            }
        }
    } while (!unique);
}

// Validate PIN format (4 digits)
int validatePin(const char *pin) {
    if (strlen(pin) != 4) return 0;
    for (int i = 0; i < 4; i++) {
        if (pin[i] < '0' || pin[i] > '9') return 0;
    }
    return 1;
}

// Validate amount is positive
int validateAmount(double amount) {
    return amount > 0;
}

// Get current timestamp
void getCurrentTimestamp(char *buffer) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, 30, "%Y-%m-%d %H:%M:%S", tm_info);
}

// Get date only
void getDateOnly(char *buffer) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, 20, "%Y-%m-%d", tm_info);
}

// Create new account
void createAccount() {
    printf("\n==================================================\n");
    printf("           ACCOUNT CREATION\n");
    printf("==================================================\n");
    
    if (accountCount >= MAX_ACCOUNTS) {
        printf("Error: Maximum accounts reached!\n");
        return;
    }
    
    Account newAccount;
    
    printf("Enter your name: ");
    fgets(newAccount.name, MAX_NAME_LEN, stdin);
    newAccount.name[strcspn(newAccount.name, "\n")] = 0;
    
    if (strlen(newAccount.name) == 0) {
        printf("Error: Name cannot be empty!\n");
        return;
    }
    
    // Get and validate PIN
    do {
        printf("Set your 4-digit PIN: ");
        fgets(newAccount.pin, MAX_PIN_LEN, stdin);
        newAccount.pin[strcspn(newAccount.pin, "\n")] = 0;
        if (!validatePin(newAccount.pin)) {
            printf("Error: PIN must be exactly 4 digits!\n");
        }
    } while (!validatePin(newAccount.pin));
    
    // Confirm PIN
    char confirmPin[MAX_PIN_LEN];
    do {
        printf("Confirm your PIN: ");
        fgets(confirmPin, MAX_PIN_LEN, stdin);
        confirmPin[strcspn(confirmPin, "\n")] = 0;
        if (strcmp(newAccount.pin, confirmPin) != 0) {
            printf("Error: PINs do not match!\n");
        }
    } while (strcmp(newAccount.pin, confirmPin) != 0);
    
    // Get initial deposit
    double initialDeposit;
    do {
        printf("Enter initial deposit amount: ");
        if (scanf("%lf", &initialDeposit) != 1) {
            printf("Error: Invalid input!\n");
            while (getchar() != '\n');
            initialDeposit = -1;
        }
        if (!validateAmount(initialDeposit)) {
            printf("Error: Please enter a valid positive amount!\n");
        }
    } while (!validateAmount(initialDeposit));
    while (getchar() != '\n');
    
    // Generate account number
    generateAccountNumber(newAccount.accountNumber);
    newAccount.balance = initialDeposit;
    newAccount.locked = 0;
    newAccount.failedAttempts = 0;
    newAccount.dailyWithdrawal = 0;
    newAccount.interestRate = 0.04f;
    getCurrentTimestamp(newAccount.createdAt);
    getDateOnly(newAccount.lastWithdrawalDate);
    
    // Add to accounts
    accounts[accountCount++] = newAccount;
    saveAccounts();
    
    // Log initial deposit
    logTransaction(newAccount.accountNumber, "DEPOSIT", initialDeposit, initialDeposit);
    
    printf("\n==================================================\n");
    printf("       ACCOUNT CREATED SUCCESSFULLY!\n");
    printf("==================================================\n");
    printf("   Account Number: %s\n", newAccount.accountNumber);
    printf("   Name: %s\n", newAccount.name);
    printf("   Initial Balance: $%.2f\n", newAccount.balance);
    printf("==================================================\n");
    
    // Generate receipt
    generateReceipt(newAccount.accountNumber, "ACCOUNT_CREATION", initialDeposit, initialDeposit, "");
}

// Authenticate user
int authenticate(char *accountNumber) {
    Account *acc = NULL;
    int index = -1;
    
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            acc = &accounts[i];
            index = i;
            break;
        }
    }
    
    if (!acc) {
        return -1; // Account not found
    }
    
    if (acc->locked) {
        return -2; // Account locked
    }
    
    for (int attempt = 1; attempt <= MAX_PIN_ATTEMPTS; attempt++) {
        char pin[MAX_PIN_LEN];
        printf("Enter PIN (Attempt %d/%d): ", attempt, MAX_PIN_ATTEMPTS);
        fgets(pin, MAX_PIN_LEN, stdin);
        pin[strcspn(pin, "\n")] = 0;
        
        if (strcmp(acc->pin, pin) == 0) {
            accounts[index].failedAttempts = 0;
            saveAccounts();
            return index; // Success
        }
        
        printf("Incorrect PIN! %d attempts remaining.\n", MAX_PIN_ATTEMPTS - attempt);
    }
    
    // Lock account
    accounts[index].failedAttempts = MAX_PIN_ATTEMPTS;
    accounts[index].locked = 1;
    saveAccounts();
    
    return -3; // Locked
}

// Login to account
char* login() {
    static char accountNumber[10];
    
    printf("\n==================================================\n");
    printf("               ATM LOGIN\n");
    printf("==================================================\n");
    
    printf("Enter account number: ");
    fgets(accountNumber, 10, stdin);
    accountNumber[strcspn(accountNumber, "\n")] = 0;
    
    int result = authenticate(accountNumber);
    
    if (result >= 0) {
        printf("\nLogin successful! Welcome, %s!\n", accounts[result].name);
        return accountNumber;
    } else if (result == -1) {
        printf("\nError: Account not found!\n");
    } else if (result == -2) {
        printf("\nError: Account is locked! Please contact admin.\n");
    } else if (result == -3) {
        printf("\nError: Account locked due to too many failed attempts!\n");
    }
    
    return NULL;
}

// Log transaction
void logTransaction(char *accountNumber, const char *type, double amount, double balanceAfter) {
    Transaction trans;
    strcpy(trans.accountNumber, accountNumber);
    getCurrentTimestamp(trans.timestamp);
    strcpy(trans.type, type);
    trans.amount = amount;
    trans.balanceAfter = balanceAfter;
    
    transactions[transactionCount++] = trans;
    saveTransactions();
}

// Check balance
void checkBalance(char *accountNumber) {
    Account *acc = NULL;
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            acc = &accounts[i];
            break;
        }
    }
    
    printf("\n==================================================\n");
    printf("           ACCOUNT BALANCE\n");
    printf("==================================================\n");
    printf("   Available Balance: $%.2f\n", acc->balance);
    printf("==================================================\n");
}

// Deposit money
void deposit(char *accountNumber) {
    printf("\n==================================================\n");
    printf("               DEPOSIT\n");
    printf("==================================================\n");
    
    Account *acc = NULL;
    int index = -1;
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            acc = &accounts[i];
            index = i;
            break;
        }
    }
    
    double amount;
    do {
        printf("Enter deposit amount: $");
        if (scanf("%lf", &amount) != 1) {
            printf("Error: Invalid input!\n");
            while (getchar() != '\n');
            amount = -1;
        }
        if (!validateAmount(amount)) {
            printf("Error: Please enter a valid positive amount!\n");
        }
    } while (!validateAmount(amount));
    while (getchar() != '\n');
    
    double oldBalance = acc->balance;
    acc->balance += amount;
    double newBalance = acc->balance;
    saveAccounts();
    
    // Log transaction
    logTransaction(accountNumber, "DEPOSIT", amount, newBalance);
    
    printf("\n==================================================\n");
    printf("           DEPOSIT SUCCESSFUL!\n");
    printf("==================================================\n");
    printf("   Deposited: $%.2f\n", amount);
    printf("   New Balance: $%.2f\n", newBalance);
    printf("==================================================\n");
    
    // Generate receipt
    generateReceipt(accountNumber, "DEPOSIT", amount, newBalance, "");
}

// Withdraw money
void withdraw(char *accountNumber) {
    printf("\n==================================================\n");
    printf("               WITHDRAWAL\n");
    printf("==================================================\n");
    
    Account *acc = NULL;
    int index = -1;
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            acc = &accounts[i];
            index = i;
            break;
        }
    }
    
    // Check and reset daily limit
    char today[20];
    getDateOnly(today);
    if (strcmp(acc->lastWithdrawalDate, today) != 0) {
        acc->dailyWithdrawal = 0;
        strcpy(acc->lastWithdrawalDate, today);
    }
    
    double remainingLimit = DAILY_WITHDRAWAL_LIMIT - acc->dailyWithdrawal;
    
    printf("Daily Withdrawal Limit: $%.2f\n", DAILY_WITHDRAWAL_LIMIT);
    printf("Already Withdrawn Today: $%.2f\n", acc->dailyWithdrawal);
    printf("Remaining Daily Limit: $%.2f\n", remainingLimit);
    
    double amount;
    do {
        printf("Enter withdrawal amount: $");
        if (scanf("%lf", &amount) != 1) {
            printf("Error: Invalid input!\n");
            while (getchar() != '\n');
            amount = -1;
            continue;
        }
        if (!validateAmount(amount)) {
            printf("Error: Please enter a valid positive amount!\n");
            continue;
        }
        if (amount > acc->balance) {
            printf("Error: Insufficient balance! Available: $%.2f\n", acc->balance);
            continue;
        }
        if (amount > remainingLimit) {
            printf("Error: Exceeds daily limit! Remaining: $%.2f\n", remainingLimit);
            continue;
        }
    } while (!validateAmount(amount) || amount > acc->balance || amount > remainingLimit);
    while (getchar() != '\n');
    
    double oldBalance = acc->balance;
    acc->balance -= amount;
    acc->dailyWithdrawal += amount;
    double newBalance = acc->balance;
    saveAccounts();
    
    // Log transaction
    logTransaction(accountNumber, "WITHDRAWAL", amount, newBalance);
    
    printf("\n==================================================\n");
    printf("           WITHDRAWAL SUCCESSFUL!\n");
    printf("==================================================\n");
    printf("   Withdrawn: $%.2f\n", amount);
    printf("   New Balance: $%.2f\n", newBalance);
    printf("   Today's Withdrawal: $%.2f\n", acc->dailyWithdrawal);
    printf("==================================================\n");
    
    // Generate receipt
    generateReceipt(accountNumber, "WITHDRAWAL", amount, newBalance, "");
}

// Fund transfer
void fundTransfer(char *accountNumber) {
    printf("\n==================================================\n");
    printf("           FUND TRANSFER\n");
    printf("==================================================\n");
    
    char receiverAcc[10];
    Account *receiver = NULL;
    
    do {
        printf("Enter receiver's account number: ");
        fgets(receiverAcc, 10, stdin);
        receiverAcc[strcspn(receiverAcc, "\n")] = 0;
        
        if (strcmp(receiverAcc, accountNumber) == 0) {
            printf("Error: Cannot transfer to your own account!\n");
            receiver = NULL;
            continue;
        }
        
        for (int i = 0; i < accountCount; i++) {
            if (strcmp(accounts[i].accountNumber, receiverAcc) == 0) {
                receiver = &accounts[i];
                break;
            }
        }
        
        if (!receiver) {
            printf("Error: Receiver's account not found!\n");
        } else if (receiver->locked) {
            printf("Error: Receiver's account is locked!\n");
            receiver = NULL;
        }
    } while (!receiver);
    
    printf("Receiver: %s\n", receiver->name);
    printf("Account: %s\n", receiver->accountNumber);
    
    char confirm[5];
    printf("Confirm transfer? (yes/no): ");
    fgets(confirm, 5, stdin);
    confirm[strcspn(confirm, "\n")] = 0;
    
    if (strcmp(confirm, "yes") != 0) {
        printf("Transfer cancelled!\n");
        return;
    }
    
    Account *sender = NULL;
    int senderIndex = -1;
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            sender = &accounts[i];
            senderIndex = i;
            break;
        }
    }
    
    double amount;
    do {
        printf("Enter transfer amount: $");
        if (scanf("%lf", &amount) != 1) {
            printf("Error: Invalid input!\n");
            while (getchar() != '\n');
            amount = -1;
            continue;
        }
        if (!validateAmount(amount)) {
            printf("Error: Please enter a valid positive amount!\n");
            continue;
        }
        if (amount > sender->balance) {
            printf("Error: Insufficient balance! Available: $%.2f\n", sender->balance);
            continue;
        }
    } while (!validateAmount(amount) || amount > sender->balance);
    while (getchar() != '\n');
    
    // Process transfer
    double senderOldBalance = sender->balance;
    sender->balance -= amount;
    double senderNewBalance = sender->balance;
    
    double receiverOldBalance = receiver->balance;
    receiver->balance += amount;
    double receiverNewBalance = receiver->balance;
    
    saveAccounts();
    
    // Log transactions
    logTransaction(accountNumber, "TRANSFER_OUT", amount, senderNewBalance);
    logTransaction(receiverAcc, "TRANSFER_IN", amount, receiverNewBalance);
    
    printf("\n==================================================\n");
    printf("           TRANSFER SUCCESSFUL!\n");
    printf("==================================================\n");
    printf("   Transferred: $%.2f\n", amount);
    printf("   To: %s (%s)\n", receiver->name, receiverAcc);
    printf("   New Balance: $%.2f\n", senderNewBalance);
    printf("==================================================\n");
    
    // Generate receipt
    char info[50];
    sprintf(info, "To: %s", receiverAcc);
    generateReceipt(accountNumber, "TRANSFER_OUT", amount, senderNewBalance, info);
}

// Get transaction history
void getTransactionHistory(char *accountNumber, int limit) {
    Transaction accTrans[MAX_TRANSACTIONS];
    int count = 0;
    
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].accountNumber, accountNumber) == 0) {
            accTrans[count++] = transactions[i];
        }
    }
    
    int start = (count > limit) ? count - limit : 0;
    
    printf("\n%-20s %-15s %-15s %-15s\n", "Date & Time", "Type", "Amount", "Balance After");
    printf("------------------------------------------------------------------\n");
    
    for (int i = start; i < count; i++) {
        printf("%-20s %-15s $%-14.2f $%-14.2f\n", 
               accTrans[i].timestamp, accTrans[i].type, 
               accTrans[i].amount, accTrans[i].balanceAfter);
    }
}

// Mini statement
void miniStatement(char *accountNumber) {
    printf("\n==================================================\n");
    printf("       MINI STATEMENT (Last 10 Transactions)\n");
    printf("==================================================\n");
    
    getTransactionHistory(accountNumber, 10);
    
    printf("==================================================\n");
}

// Change PIN
void changePin(char *accountNumber) {
    printf("\n==================================================\n");
    printf("               CHANGE PIN\n");
    printf("==================================================\n");
    
    Account *acc = NULL;
    int index = -1;
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            acc = &accounts[i];
            index = i;
            break;
        }
    }
    
    char oldPin[MAX_PIN_LEN];
    printf("Enter current PIN: ");
    fgets(oldPin, MAX_PIN_LEN, stdin);
    oldPin[strcspn(oldPin, "\n")] = 0;
    
    if (strcmp(acc->pin, oldPin) != 0) {
        printf("Error: Incorrect current PIN!\n");
        return;
    }
    
    char newPin[MAX_PIN_LEN];
    do {
        printf("Enter new 4-digit PIN: ");
        fgets(newPin, MAX_PIN_LEN, stdin);
        newPin[strcspn(newPin, "\n")] = 0;
        if (!validatePin(newPin)) {
            printf("Error: PIN must be exactly 4 digits!\n");
        }
    } while (!validatePin(newPin));
    
    char confirmPin[MAX_PIN_LEN];
    do {
        printf("Confirm new PIN: ");
        fgets(confirmPin, MAX_PIN_LEN, stdin);
        confirmPin[strcspn(confirmPin, "\n")] = 0;
        if (strcmp(newPin, confirmPin) != 0) {
            printf("Error: PINs do not match!\n");
        }
    } while (strcmp(newPin, confirmPin) != 0);
    
    strcpy(accounts[index].pin, newPin);
    saveAccounts();
    
    printf("\nPIN changed successfully!\n");
}

// Generate receipt
void generateReceipt(char *accountNumber, const char *transType, double amount, double balanceAfter, const char *additionalInfo) {
    char filename[100];
    char timestamp[30];
    getCurrentTimestamp(timestamp);
    
    sprintf(filename, "receipts/receipt_%s_%s.txt", accountNumber, timestamp);
    for (int i = 0; filename[i]; i++) {
        if (filename[i] == ':' || filename[i] == ' ') filename[i] = '_';
    }
    
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Error generating receipt!\n");
        return;
    }
    
    fprintf(fp, "================================================================\n");
    fprintf(fp, "                  ATM TRANSACTION RECEIPT                      \n");
    fprintf(fp, "================================================================\n");
    fprintf(fp, "  Receipt ID: RCP%08d\n", rand() % 100000000);
    fprintf(fp, "  Date & Time: %s\n", timestamp);
    fprintf(fp, "  Account Number: %s\n", accountNumber);
    fprintf(fp, "================================================================\n");
    fprintf(fp, "  Transaction Type: %s\n", transType);
    fprintf(fp, "  Amount: $%.2f\n", amount);
    fprintf(fp, "  Balance After: $%.2f\n", balanceAfter);
    fprintf(fp, "================================================================\n");
    if (strlen(additionalInfo) > 0) {
        fprintf(fp, "  %s\n", additionalInfo);
    }
    fprintf(fp, "\n              Thank you for using our ATM!\n");
    fprintf(fp, "                    Keep your card safe\n");
    fprintf(fp, "================================================================\n");
    
    fclose(fp);
    
    printf("\nReceipt generated: %s\n", filename);
}

// Calculate interest
void calculateInterest(char *accountNumber) {
    printf("\n==================================================\n");
    printf("           INTEREST CALCULATOR\n");
    printf("==================================================\n");
    
    Account *acc = NULL;
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            acc = &accounts[i];
            break;
        }
    }
    
    double balance = acc->balance;
    float rate = acc->interestRate;
    
    double monthlyInterest = balance * (rate / 12);
    double annualInterest = balance * rate;
    
    printf("\n   Current Balance: $%.2f\n", balance);
    printf("   Interest Rate: %.1f%% per annum\n", rate * 100);
    printf("\n   Monthly Interest: $%.2f\n", monthlyInterest);
    printf("   Annual Interest: $%.2f\n", annualInterest);
    printf("\n   Note: Interest is calculated but not credited automatically.\n");
    printf("==================================================\n");
}

// Admin login
int adminLogin() {
    char adminId[20], password[20];
    
    printf("\n==================================================\n");
    printf("               ADMIN LOGIN\n");
    printf("==================================================\n");
    
    printf("Enter Admin ID: ");
    fgets(adminId, 20, stdin);
    adminId[strcspn(adminId, "\n")] = 0;
    
    printf("Enter Admin Password: ");
    fgets(password, 20, stdin);
    password[strcspn(password, "\n")] = 0;
    
    if (strcmp(adminId, "admin") == 0 && strcmp(password, "admin123") == 0) {
        printf("\nAdmin login successful!\n");
        return 1;
    } else {
        printf("\nInvalid admin credentials!\n");
        return 0;
    }
}

// Admin panel
void adminPanel() {
    if (!adminLogin()) return;
    
    int choice;
    while (1) {
        printf("\n==================================================\n");
        printf("               ADMIN PANEL\n");
        printf("==================================================\n");
        printf("   1. View All Accounts\n");
        printf("   2. Delete Account\n");
        printf("   3. Unlock Account\n");
        printf("   4. View Total Bank Balance\n");
        printf("   5. View All Transactions\n");
        printf("   6. Back to Main Menu\n");
        printf("==================================================\n");
        
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Error: Invalid input!\n");
            continue;
        }
        while (getchar() != '\n');
        
        switch (choice) {
            case 1: viewAllAccounts(); break;
            case 2: deleteAccount(); break;
            case 3: unlockAccount(); break;
            case 4: viewTotalBalance(); break;
            case 5: viewAllTransactions(); break;
            case 6: return;
            default: printf("Invalid choice!\n");
        }
    }
}

// View all accounts
void viewAllAccounts() {
    printf("\n================================================================\n");
    printf("                    ALL ACCOUNTS\n");
    printf("================================================================\n");
    printf("\n%-12s %-20s %-15s %-10s\n", "Account No", "Name", "Balance", "Status");
    printf("------------------------------------------------------------------\n");
    
    for (int i = 0; i < accountCount; i++) {
        char *status = accounts[i].locked ? "LOCKED" : "ACTIVE";
        printf("%-12s %-20s $%-14.2f %-10s\n", 
               accounts[i].accountNumber, accounts[i].name, 
               accounts[i].balance, status);
    }
    
    printf("================================================================\n");
    printf("   Total Accounts: %d\n", accountCount);
}

// Delete account
void deleteAccount() {
    char accNum[10];
    printf("Enter account number to delete: ");
    fgets(accNum, 10, stdin);
    accNum[strcspn(accNum, "\n")] = 0;
    
    int index = -1;
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accNum) == 0) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf("Account not found!\n");
        return;
    }
    
    char confirm[5];
    printf("Delete account %s? Type 'yes' to confirm: ", accNum);
    fgets(confirm, 5, stdin);
    confirm[strcspn(confirm, "\n")] = 0;
    
    if (strcmp(confirm, "yes") != 0) {
        printf("Deletion cancelled!\n");
        return;
    }
    
    // Remove account
    for (int i = index; i < accountCount - 1; i++) {
        accounts[i] = accounts[i + 1];
    }
    accountCount--;
    saveAccounts();
    
    // Remove transactions
    int newCount = 0;
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].accountNumber, accNum) != 0) {
            transactions[newCount++] = transactions[i];
        }
    }
    transactionCount = newCount;
    saveTransactions();
    
    printf("Account deleted successfully!\n");
}

// Unlock account
void unlockAccount() {
    char accNum[10];
    printf("Enter account number to unlock: ");
    fgets(accNum, 10, stdin);
    accNum[strcspn(accNum, "\n")] = 0;
    
    int index = -1;
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accNum) == 0) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf("Account not found!\n");
        return;
    }
    
    if (!accounts[index].locked) {
        printf("Account is not locked!\n");
        return;
    }
    
    accounts[index].locked = 0;
    accounts[index].failedAttempts = 0;
    saveAccounts();
    
    printf("Account unlocked successfully!\n");
}

// View total balance
void viewTotalBalance() {
    double total = 0;
    for (int i = 0; i < accountCount; i++) {
        total += accounts[i].balance;
    }
    
    printf("\n==================================================\n");
    printf("           TOTAL BANK BALANCE\n");
    printf("==================================================\n");
    printf("   Total Accounts: %d\n", accountCount);
    printf("   Total Balance: $%.2f\n", total);
    printf("==================================================\n");
}

// View all transactions
void viewAllTransactions() {
    printf("\n================================================================\n");
    printf("                    ALL TRANSACTIONS\n");
    printf("================================================================\n");
    
    for (int i = 0; i < transactionCount; i++) {
        printf("\n   Account: %s\n", transactions[i].accountNumber);
        printf("   %-20s %-15s $%-14.2f $%-14.2f\n", 
               transactions[i].timestamp, transactions[i].type,
               transactions[i].amount, transactions[i].balanceAfter);
    }
    
    printf("================================================================\n");
    printf("   Total Transactions: %d\n", transactionCount);
}

// User menu
void userMenu(char *accountNumber) {
    int choice;
    while (1) {
        printf("\n==================================================\n");
        printf("               ATM MAIN MENU\n");
        printf("==================================================\n");
        printf("   1. Check Balance\n");
        printf("   2. Deposit\n");
        printf("   3. Withdraw\n");
        printf("   4. Fund Transfer\n");
        printf("   5. Mini Statement\n");
        printf("   6. Change PIN\n");
        printf("   7. Interest Calculator\n");
        printf("   8. Logout\n");
        printf("==================================================\n");
        
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Error: Invalid input!\n");
            continue;
        }
        while (getchar() != '\n');
        
        switch (choice) {
            case 1: checkBalance(accountNumber); break;
            case 2: deposit(accountNumber); break;
            case 3: withdraw(accountNumber); break;
            case 4: fundTransfer(accountNumber); break;
            case 5: miniStatement(accountNumber); break;
            case 6: changePin(accountNumber); break;
            case 7: calculateInterest(accountNumber); break;
            case 8: printf("\nLogged out successfully!\n"); return;
            default: printf("Invalid choice! Please try again.\n");
        }
    }
}

// Main menu
void mainMenu() {
    int choice;
    while (1) {
        printf("\n==================================================\n");
        printf("        WELCOME TO ENHANCED ATM SYSTEM\n");
        printf("==================================================\n");
        printf("   +-------------------------------------------+\n");
        printf("   |              MAIN MENU                   |\n");
        printf("   +-------------------------------------------+\n");
        printf("   |  1. Create New Account                   |\n");
        printf("   |  2. Login to Existing Account            |\n");
        printf("   |  3. Admin Panel                          |\n");
        printf("   |  4. Exit                                 |\n");
        printf("   +-------------------------------------------+\n");
        printf("==================================================\n");
        
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Error: Invalid input!\n");
            continue;
        }
        while (getchar() != '\n');
        
        switch (choice) {
            case 1: createAccount(); break;
            case 2: 
                {
                    char *accNum = login();
                    if (accNum) userMenu(accNum);
                }
                break;
            case 3: adminPanel(); break;
            case 4: 
                printf("\nThank you for using our ATM system!\n");
                printf("   Have a great day!\n");
                return;
            default: printf("Invalid choice! Please try again.\n");
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    ensureFilesExist();
    loadAccounts();
    loadTransactions();
    
    mainMenu();
    
    return 0;
}
