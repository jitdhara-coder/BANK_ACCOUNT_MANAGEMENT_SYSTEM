#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
#define DATA_FILE "accounts.dat"
#define NAME_LEN 50
 
typedef struct {
    int accountNo;
    char name[NAME_LEN];
    double balance;
} Account;
 
/* Function declarations */
void clearInput(void);
int accountExists(int accountNo);
void createAccount(void);
void displayAccount(void);
int updateAccount(int accountNo, double newBalance);
void depositMoney(void);
void withdrawMoney(void);
void checkBalance(void);
 
/* Clear extra characters from the input buffer */
void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}
 
/* Check whether an account number already exists */
int accountExists(int accountNo) {
    FILE *fp = fopen(DATA_FILE, "rb");
    Account acc;
 
    if (fp == NULL) return 0;
 
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.accountNo == accountNo) {
            fclose(fp);
            return 1;
        }
    }
 
    fclose(fp);
    return 0;
}
 
/* Create and save a new account */
void createAccount(void) {
    FILE *fp;
    Account acc;
 
    printf("\nEnter account number: ");
    if (scanf("%d", &acc.accountNo) != 1 || acc.accountNo <= 0) {
        printf("Invalid account number.\n");
        clearInput();
        return;
    }
    clearInput();
 
    if (accountExists(acc.accountNo)) {
        printf("An account with this number already exists.\n");
        return;
    }
 
    printf("Enter account holder name: ");
    if (fgets(acc.name, sizeof(acc.name), stdin) == NULL) {
        printf("Unable to read name.\n");
        return;
    }
 
    acc.name[strcspn(acc.name, "\n")] = '\0';
    if (strlen(acc.name) == 0) {
        printf("Name cannot be empty.\n");
        return;
    }
 
    printf("Enter opening balance: ");
    if (scanf("%lf", &acc.balance) != 1 || acc.balance < 0) {
        printf("Invalid opening balance.\n");
        clearInput();
        return;
    }
    clearInput();
 
    fp = fopen(DATA_FILE, "ab");
    if (fp == NULL) {
        printf("Error opening account file.\n");
        return;
    }
 
    if (fwrite(&acc, sizeof(Account), 1, fp) == 1)
        printf("Account created successfully.\n");
    else
        printf("Error saving account.\n");
 
    fclose(fp);
}
 
/* Search for and display account details */
void displayAccount(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    Account acc;
    int number, found = 0;
 
    if (fp == NULL) {
        printf("No account records found.\n");
        return;
    }
 
    printf("\nEnter account number: ");
    if (scanf("%d", &number) != 1) {
        printf("Invalid input.\n");
        clearInput();
        fclose(fp);
        return;
    }
    clearInput();
 
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.accountNo == number) {
            printf("\nAccount Number : %d\n", acc.accountNo);
            printf("Account Holder : %s\n", acc.name);
            printf("Balance        : %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }
 
    if (!found) printf("Account not found.\n");
    fclose(fp);
}
 
/* Update the balance of an existing record */
int updateAccount(int accountNo, double newBalance) {
    FILE *fp = fopen(DATA_FILE, "r+b");
    Account acc;
 
    if (fp == NULL) return 0;
 
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.accountNo == accountNo) {
            acc.balance = newBalance;
 
            if (fseek(fp, -(long)sizeof(Account), SEEK_CUR) != 0) {
                fclose(fp);
                return 0;
            }
 
            if (fwrite(&acc, sizeof(Account), 1, fp) != 1) {
                fclose(fp);
                return 0;
            }
 
            fclose(fp);
            return 1;
        }
    }
 
    fclose(fp);
    return 0;
}
 
/* Deposit money */
void depositMoney(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    Account acc;
    double amount;
    int number, found = 0;
 
    if (fp == NULL) {
        printf("No account records found.\n");
        return;
    }
 
    printf("\nEnter account number: ");
    if (scanf("%d", &number) != 1) {
        printf("Invalid input.\n");
        clearInput();
        fclose(fp);
        return;
    }
 
    printf("Enter deposit amount: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) {
        printf("Amount must be greater than zero.\n");
        clearInput();
        fclose(fp);
        return;
    }
    clearInput();
 
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.accountNo == number) {
            found = 1;
            break;
        }
    }
    fclose(fp);
 
    if (!found) {
        printf("Account not found.\n");
        return;
    }
 
    if (updateAccount(number, acc.balance + amount))
        printf("Deposit successful. New balance: %.2f\n",
               acc.balance + amount);
    else
        printf("Unable to update account.\n");
}
 
/* Withdraw money */
void withdrawMoney(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    Account acc;
    double amount;
    int number, found = 0;
 
    if (fp == NULL) {
        printf("No account records found.\n");
        return;
    }
 
    printf("\nEnter account number: ");
    if (scanf("%d", &number) != 1) {
        printf("Invalid input.\n");
        clearInput();
        fclose(fp);
        return;
    }
 
    printf("Enter withdrawal amount: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) {
        printf("Amount must be greater than zero.\n");
        clearInput();
        fclose(fp);
        return;
    }
    clearInput();
 
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.accountNo == number) {
            found = 1;
            break;
        }
    }
    fclose(fp);
 
    if (!found) {
        printf("Account not found.\n");
        return;
    }
 
    if (amount > acc.balance) {
        printf("Insufficient balance. Available balance: %.2f\n",
               acc.balance);
        return;
    }
 
    if (updateAccount(number, acc.balance - amount))
        printf("Withdrawal successful. New balance: %.2f\n",
               acc.balance - amount);
    else
        printf("Unable to update account.\n");
}
 
/* Check current balance */
void checkBalance(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    Account acc;
    int number, found = 0;
 
    if (fp == NULL) {
        printf("No account records found.\n");
        return;
    }
 
    printf("\nEnter account number: ");
    if (scanf("%d", &number) != 1) {
        printf("Invalid input.\n");
        clearInput();
        fclose(fp);
        return;
    }
    clearInput();
 
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.accountNo == number) {
            printf("Current balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }
 
    if (!found) printf("Account not found.\n");
    fclose(fp);
}
 
/* Main menu */
int main(void) {
    int choice;
 
    do {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Create a new bank account\n");
        printf("2. Display account details\n");
        printf("3. Deposit money\n");
        printf("4. Withdraw money\n");
        printf("5. Check current balance\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
 
        if (scanf("%d", &choice) != 1) {
            printf("Please enter a valid menu number.\n");
            clearInput();
            continue;
        }
        clearInput();
 
        switch (choice) {
            case 1: createAccount(); break;
            case 2: displayAccount(); break;
            case 3: depositMoney(); break;
            case 4: withdrawMoney(); break;
            case 5: checkBalance(); break;
            case 0:
                printf("Thank you for using the system.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
 
    return 0;
}
