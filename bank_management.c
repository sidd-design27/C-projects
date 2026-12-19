/*
 * Bank Account Management System (Educational Simulation)
 * Uses structures and file handling to store account records.
 * This is NOT real banking software. Do not use real personal or financial data.
 *
 * Compile: gcc bank_management.c -o bank
 * Run:     ./bank             (Windows: bank.exe)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "accounts.dat"
#define NAME_LEN 80

typedef struct {
    int accountNumber;
    char holderName[NAME_LEN];
    double balance;
} Account;

void createAccount(void);
void viewAccount(void);
void depositMoney(void);
void withdrawMoney(void);
void listAccounts(void);
void clearInput(void);

int main(void) {
    int choice;

    do {
        printf("\n========== BANK ACCOUNT MANAGEMENT ==========\n");
        printf("1. Create account\n");
        printf("2. View account\n");
        printf("3. Deposit money\n");
        printf("4. Withdraw money\n");
        printf("5. List all accounts\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a valid number.\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: createAccount(); break;
            case 2: viewAccount(); break;
            case 3: depositMoney(); break;
            case 4: withdrawMoney(); break;
            case 5: listAccounts(); break;
            case 0: printf("Exiting bank system. Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard extra input */
    }
}

static int findAccount(int accountNumber, Account *result, long *position) {
    FILE *file = fopen(FILE_NAME, "rb");
    Account account;
    long currentPosition;

    if (file == NULL) return 0;

    while ((currentPosition = ftell(file)) >= 0 &&
           fread(&account, sizeof(Account), 1, file) == 1) {
        if (account.accountNumber == accountNumber) {
            if (result != NULL) *result = account;
            if (position != NULL) *position = currentPosition;
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

void createAccount(void) {
    Account account;
    FILE *file;

    printf("Choose a positive account number: ");
    if (scanf("%d", &account.accountNumber) != 1 ||
        account.accountNumber <= 0) {
        printf("Invalid account number.\n");
        clearInput();
        return;
    }
    clearInput();

    if (findAccount(account.accountNumber, NULL, NULL)) {
        printf("That account number already exists.\n");
        return;
    }

    printf("Enter account holder name: ");
    if (fgets(account.holderName, sizeof(account.holderName), stdin) == NULL)
        return;
    account.holderName[strcspn(account.holderName, "\n")] = '\0';

    if (account.holderName[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }

    printf("Enter opening balance: ");
    if (scanf("%lf", &account.balance) != 1 || account.balance < 0) {
        printf("Balance must be a valid non-negative amount.\n");
        clearInput();
        return;
    }
    clearInput();

    file = fopen(FILE_NAME, "ab");
    if (file == NULL) {
        perror("Could not open account file");
        return;
    }

    if (fwrite(&account, sizeof(Account), 1, file) == 1)
        printf("Account created successfully. Account number: %d\n",
               account.accountNumber);
    else
        printf("Could not save account.\n");

    fclose(file);
}

void viewAccount(void) {
    int number;
    Account account;

    printf("Enter account number: ");
    if (scanf("%d", &number) != 1) {
        printf("Invalid account number.\n");
        clearInput();
        return;
    }
    clearInput();

    if (findAccount(number, &account, NULL)) {
        printf("\nAccount details\n");
        printf("Account number : %d\n", account.accountNumber);
        printf("Holder name    : %s\n", account.holderName);
        printf("Balance        : %.2f\n", account.balance);
    } else {
        printf("Account not found.\n");
    }
}

static void changeBalance(int isDeposit) {
    int number;
    double amount;
    Account account;
    long position;
    FILE *file;

    printf("Enter account number: ");
    if (scanf("%d", &number) != 1) {
        printf("Invalid account number.\n");
        clearInput();
        return;
    }

    printf("Enter amount: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) {
        printf("Amount must be greater than zero.\n");
        clearInput();
        return;
    }
    clearInput();

    if (!findAccount(number, &account, &position)) {
        printf("Account not found.\n");
        return;
    }

    if (!isDeposit && amount > account.balance) {
        printf("Insufficient balance.\n");
        return;
    }

    account.balance += isDeposit ? amount : -amount;

    file = fopen(FILE_NAME, "rb+");
    if (file == NULL) {
        perror("Could not update account file");
        return;
    }

    if (fseek(file, position, SEEK_SET) != 0 ||
        fwrite(&account, sizeof(Account), 1, file) != 1) {
        printf("Could not update account.\n");
    } else {
        printf("%s successful. New balance: %.2f\n",
               isDeposit ? "Deposit" : "Withdrawal", account.balance);
    }

    fclose(file);
}

void depositMoney(void) {
    changeBalance(1);
}

void withdrawMoney(void) {
    changeBalance(0);
}

void listAccounts(void) {
    FILE *file = fopen(FILE_NAME, "rb");
    Account account;
    int found = 0;

    if (file == NULL) {
        printf("No accounts have been created yet.\n");
        return;
    }

    printf("\n%-15s %-25s %-15s\n",
           "ACCOUNT NO.", "HOLDER NAME", "BALANCE");
    printf("----------------------------------------------------------\n");

    while (fread(&account, sizeof(Account), 1, file) == 1) {
        printf("%-15d %-25.25s %-15.2f\n",
               account.accountNumber, account.holderName, account.balance);
        found = 1;
    }

    if (!found) printf("No accounts found.\n");
    fclose(file);
}
