#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 100
struct Transaction {
    char date[11];
    char type[20];
    float amount;
    float balanceAfter;
};
struct BankAccount {
    int accountNumber;
    char accountType[20];
    char customerName[50];
    float balance;
    float interestRate;
    float minBalance;
    char creationDate[11];
    char lastTransactionDate[11];
    struct Transaction transactions[MAX_TRANSACTIONS];
    int transactionCount;
};
struct BankAccount accounts[MAX_ACCOUNTS];
int accountCount = 0;
int nextAccountNumber = 1001;

void createAccount();
void deposit();
void withdraw();
void displayAccount();
void displayAllAccounts();
void addTransaction(struct BankAccount *acc, char *type, float amount);
void displayTransactionHistory();
int findAccount(int accNumber);
void getCurrentDate(char *dateStr);
int main() {
    int choice;
    printf("--- Bank Account Management System ---\n");
    do{
        printf("\n1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Display Account\n");
        printf("5. Display All Accounts\n");
        printf("6. Transaction History\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: displayAccount(); break;
            case 5: displayAllAccounts(); break;
            case 6: displayTransactionHistory(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 7);
    
    return 0;
}
void getCurrentDate(char *dateStr) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(dateStr, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}
void createAccount() {
    if(accountCount >= MAX_ACCOUNTS) {
        printf("Maximum account limit reached!\n");
        return;
    }
    struct BankAccount newAccount;
    int typeChoice;
    float initialDeposit;
    printf("\nEnter customer name: ");
    scanf(" %[^\n]", newAccount.customerName);
    printf("\nSelect account type:\n");
    printf("1. Savings (Min: $1000, Interest: 4%%)\n");
    printf("2. Current (Min: $5000, Interest: 0%%)\n");
    printf("3. Fixed Deposit (Min: $10000, Interest: 7%%)\n");
    printf("Enter choice: ");
    scanf("%d", &typeChoice);
    switch(typeChoice) {
        case 1:
            strcpy(newAccount.accountType, "Savings");
            newAccount.minBalance = 1000;
            newAccount.interestRate = 4.0;
            break;
        case 2:
            strcpy(newAccount.accountType, "Current");
            newAccount.minBalance = 5000;
            newAccount.interestRate = 0.0;
            break;
        case 3:
            strcpy(newAccount.accountType, "Fixed Deposit");
            newAccount.minBalance = 10000;
            newAccount.interestRate = 7.0;
            break;
        default:
            printf("Invalid choice! Setting as Savings account.\n");
            strcpy(newAccount.accountType, "Savings");
            newAccount.minBalance = 1000;
            newAccount.interestRate = 4.0;
    }
    do {
        printf("Enter initial deposit: $");
        scanf("%f", &initialDeposit);
        
        if(initialDeposit < newAccount.minBalance) {
            printf("Minimum balance for %s account is $%.2f\n", 
                   newAccount.accountType, newAccount.minBalance);
        }
    } while(initialDeposit < newAccount.minBalance);
    newAccount.accountNumber = nextAccountNumber++;
    newAccount.balance = initialDeposit;
    newAccount.transactionCount = 0;
    getCurrentDate(newAccount.creationDate);
    strcpy(newAccount.lastTransactionDate, newAccount.creationDate);
    addTransaction(&newAccount, "Initial Deposit", initialDeposit);
    accounts[accountCount++] = newAccount;
    printf("\nAccount created successfully!\n");
    printf("Account Number: %d\n", newAccount.accountNumber);
    printf("Account Type: %s\n", newAccount.accountType);
    printf("Initial Balance: $%.2f\n", newAccount.balance);
}
void addTransaction(struct BankAccount *acc, char *type, float amount) {
    if(acc->transactionCount >= MAX_TRANSACTIONS) {
        printf("Transaction history full!\n");
        return;
    }
    struct Transaction *t = &acc->transactions[acc->transactionCount];
    getCurrentDate(t->date);
    strcpy(t->type, type);
    t->amount = amount;
    t->balanceAfter = acc->balance;
    strcpy(acc->lastTransactionDate, t->date);
    acc->transactionCount++;
}
int i;
int findAccount(int accNumber) {
    for( i = 0; i < accountCount; i++) {
        if(accounts[i].accountNumber == accNumber) {
            return i;
        }
    }
    return -1;
}
void deposit() {
    int accNumber;
    float amount;
    printf("Enter account number: ");
    scanf("%d", &accNumber);
    int index = findAccount(accNumber);
    if(index == -1) {
        printf("Account not found!\n");
        return;
    }
    printf("Enter deposit amount: $");
    scanf("%f", &amount);
    if(amount <= 0) {
        printf("Invalid amount!\n");
        return;
    }
    accounts[index].balance += amount;
    addTransaction(&accounts[index], "Deposit", amount);
    printf("Deposit successful! New balance: $%.2f\n", accounts[index].balance);
}
void withdraw() {
    int accNumber;
    float amount;
    printf("Enter account number: ");
    scanf("%d", &accNumber);
    int index = findAccount(accNumber);
    if(index == -1) {
        printf("Account not found!\n");
        return;
    }
    printf("Enter withdrawal amount: $");
    scanf("%f", &amount);
    if(amount <= 0) {
        printf("Invalid amount!\n");
        return;
    }
    
    if(accounts[index].balance - amount < accounts[index].minBalance) {
        printf("Insufficient balance! Minimum balance required: $%.2f\n", 
               accounts[index].minBalance);
        return;
    }
    
    accounts[index].balance -= amount;
    addTransaction(&accounts[index], "Withdrawal", amount);
    
    printf("Withdrawal successful! New balance: $%.2f\n", accounts[index].balance);
}

void displayAccount() {
    int accNumber;
    
    printf("Enter account number: ");
    scanf("%d", &accNumber);
    
    int index = findAccount(accNumber);
    if(index == -1) {
        printf("Account not found!\n");
        return;
    }
    
    struct BankAccount *acc = &accounts[index];
    
    printf("\n=== Account Details ===\n");
    printf("Account Number: %d\n", acc->accountNumber);
    printf("Customer Name: %s\n", acc->customerName);
    printf("Account Type: %s\n", acc->accountType);
    printf("Balance: $%.2f\n", acc->balance);
    printf("Interest Rate: %.1f%%\n", acc->interestRate);
    printf("Minimum Balance: $%.2f\n", acc->minBalance);
    printf("Creation Date: %s\n", acc->creationDate);
    printf("Last Transaction Date: %s\n", acc->lastTransactionDate);
    
    float interest = acc->balance * acc->interestRate / 100;
    if(interest > 0) {
        printf("Projected Annual Interest: $%.2f\n", interest);
    }
}

void displayAllAccounts() {
    if(accountCount == 0) {
        printf("No accounts found!\n");
        return;
    }
    
    printf("\n%-15s %-20s %-15s %-12s %-15s\n", 
           "Account No", "Customer Name", "Account Type", "Balance", "Interest Rate");
    printf("____________________________________________________________________________\n");
    int i;
    for( i = 0; i < accountCount; i++) {
        printf("%-15d %-20s %-15s $%-11.2f %-14.1f%%\n",
               accounts[i].accountNumber, accounts[i].customerName,
               accounts[i].accountType, accounts[i].balance, accounts[i].interestRate);
    }
}
void displayTransactionHistory() {
    int accNumber,i;
    
    printf("Enter account number: ");
    scanf("%d", &accNumber);
    
    int index = findAccount(accNumber);
    if(index == -1) {
        printf("Account not found!\n");
        return;
    }
    
    struct BankAccount *acc = &accounts[index];
    
    printf("\n=== Transaction History for Account %d ===\n", accNumber);
    printf("%-12s %-15s %-10s %-12s\n", "Date", "Type", "Amount", "Balance After");
    printf("_______________________________________________________________________\n");
    
    for(i = 0; i < acc->transactionCount; i++) {
        printf("%-12s %-15s $%-9.2f $%-11.2f\n",
               acc->transactions[i].date, acc->transactions[i].type,
               acc->transactions[i].amount, acc->transactions[i].balanceAfter);
    }
    
    if(acc->transactionCount == 0) {
        printf("No transactions found.\n");
    }
}
