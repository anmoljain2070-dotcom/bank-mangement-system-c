

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int acc_no;
    char name[50];
    int pin;
    float balance;
};

void createAccount() {
    struct Account acc;
    FILE *fp = fopen("bank_data.dat", "ab");
    if (fp == NULL) {
        printf("File open karne mein error!\n");
        return;
    }

    printf("\nAccount Number set karein (e.g., 101): ");
    scanf("%d", &acc.acc_no);
    printf("Apna naam dalein: ");
    scanf(" %[^\n]", acc.name);
    printf("4-digit PIN set karein: ");
    scanf("%d", &acc.pin);
    printf("Shuruati jama rashi (Initial Deposit): ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(struct Account), 1, fp);
    fclose(fp);
    printf("\nAccount safaltapoorvak ban gaya!\n");
}

void depositWithdraw(int isDeposit) {
    int acc_no, pin, found = 0;
    float amount;
    struct Account acc;
    FILE *fp = fopen("bank_data.dat", "rb+");

    if (fp == NULL) {
        printf("\nKoi account record nahi mila!\n");
        return;
    }

    printf("\nAccount Number dalein: ");
    scanf("%d", &acc_no);
    printf("PIN dalein: ");
    scanf("%d", &pin);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.acc_no == acc_no && acc.pin == pin) {
            found = 1;
            if (isDeposit) {
                printf("Jama karne wali rashi (Amount): ");
                scanf("%f", &amount);
                if (amount > 0) {
                    acc.balance += amount;
                    printf("Rs. %.2f jama ho gaye. Naya Balance: Rs. %.2f\n", amount, acc.balance);
                } else {
                    printf("Sahi rashi dalein!\n");
                }
            } else {
                printf("Nikalne wali rashi (Amount): ");
                scanf("%f", &amount);
                if (amount > 0 && amount <= acc.balance) {
                    acc.balance -= amount;
                    printf("Rs. %.2f nikal liye gaye. Bacha Balance: Rs. %.2f\n", amount, acc.balance);
                } else {
                    printf("Kam balance ya galat rashi!\n");
                }
            }

            fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
            fwrite(&acc, sizeof(struct Account), 1, fp);
            break;
        }
    }

    if (!found) {
        printf("Galat Account Number ya PIN!\n");
    }
    fclose(fp);
}

void checkBalance() {
    int acc_no, pin, found = 0;
    struct Account acc;
    FILE *fp = fopen("bank_data.dat", "rb");

    if (fp == NULL) {
        printf("\nKoi account record nahi mila!\n");
        return;
    }

    printf("\nAccount Number dalein: ");
    scanf("%d", &acc_no);
    printf("PIN dalein: ");
    scanf("%d", &pin);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.acc_no == acc_no && acc.pin == pin) {
            found = 1;
            printf("\n--- Account Details ---\n");
            printf("Account Holder: %s\n", acc.name);
            printf("Account Number: %d\n", acc.acc_no);
            printf("Current Balance: Rs. %.2f\n", acc.balance);
            break;
        }
    }

    if (!found) {
        printf("Galat Account Number ya PIN!\n");
    }
    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n=== BANK MANAGEMENT SYSTEM (C) ===\n");
        printf("1. Naya Account Kholein\n");
        printf("2. Paise Jama Karein (Deposit)\n");
        printf("3. Paise Nikalein (Withdraw)\n");
        printf("4. Balance Check Karein\n");
        printf("5. Bahar Niklein (Exit)\n");
        printf("Apna option chunein (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                depositWithdraw(1);
                break;
            case 3:
                depositWithdraw(0);
                break;
            case 4:
                checkBalance();
                break;
            case 5:
                printf("Dhanyavaad!\n");
                exit(0);
            default:
                printf("Galat option! Dobara chunein.\n");
        }
    }
    return 0;
}
