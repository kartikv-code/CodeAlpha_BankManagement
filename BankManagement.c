#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account
{
    int acc_no;
    char name[50];
    float balance;
};

const char *filename = "account.data";
void deposit();
void withdraw();
void balanceEnquiry();
void menu();

int main() {
    FILE *fp = fopen(filename,"rb");
    if( fp==NULL) {
        struct Account acc = { 1001 , "Default User", 0.0};
        fp = fopen(filename,"wb");
        fwrite(&acc , sizeof(acc) , 1 , fp);
        fclose(fp);
    } else {
        fclose(fp);
    }

menu();
return 0;
}
void menu() {
    int choice;
    while(1) {
        printf("\n Bank Account Management System \n");
        printf("1. Deposit.\n");
        printf("2. Withraw.\n");
        printf("3. Balance Enquiry.\n");
        printf("4. Exit.\n");
        printf("Enter your choice.\n");
        scanf("%d",&choice);

        switch(choice) {
            case 1:
            deposit();
            break;

            case 2:
            withdraw();
            break;

            case 3:
            balanceEnquiry();
            break;
            
            case 4:
            exit(0);
            break;

            default:
            printf("Invalid Choice.\n");
        }
    }
}

void deposit() {
    float amount;
    struct Account acc;
    FILE *fp = fopen(filename, "rb+");
    fread(&acc , sizeof(acc), 1,fp);

    printf("Enter the amount to deposit:\n");
    scanf("%f", &amount);
    acc.balance += amount;
    fseek(fp,0,SEEK_SET);
    fwrite(&acc , sizeof(acc), 1, fp);
    fclose(fp);

    printf("Deposited %.2f successfully. New balance = %.2f \n" , amount, acc.balance);
}

void withdraw() {
    float amount;
    struct Account acc;
    FILE *fp = fopen(filename,"rb+");
    fread(&acc ,sizeof(acc), 1, fp);

    printf("Enter the amount to withraw:\n");
    scanf("%f", &amount);

    if(amount<=acc.balance) {
        acc.balance -= amount;
        fseek(fp,0,SEEK_SET);
        fwrite(&acc, sizeof(acc), 1,fp);
        printf("Withdrawn %.2f successfully. New balance += %.2f \n", amount, acc.balance);
    } else {
        printf("Insufficient balance!\n");
    }
    fclose(fp);
}

void balanceEnquiry() {
    struct Account acc;
    FILE *fp = fopen(filename, "rb");
    fread(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("\n Account Information \n");
    printf("Account Number : %d\n", acc.acc_no);
    printf("Name           : %s\n", acc.name);
    printf("Balance        : %.2f\n", acc.balance);
}