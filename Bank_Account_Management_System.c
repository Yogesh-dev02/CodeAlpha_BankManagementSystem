#include <stdio.h>
#include <stdlib.h>
struct Bank
{
    int accountNumber;
    char name[50];
    float balance;
};
void createAccount();
void deposit();
void withdraw();
void balanceEnquiry();
int main()
{
    int choice;
    while(1)
    {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
                createAccount();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                balanceEnquiry();
                break;
            case 5:
                printf("\nThank you for using our banking system!");
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.");
        }
    }
    return 0;
}
void createAccount()
{
    FILE *fp;
    struct Bank b, temp;
    fp = fopen("bank.dat", "ab+");
    if(fp == NULL)
    {
        printf("File opening error!");
        return;
    }
    printf("Enter Account Number: ");
    scanf("%d", &b.accountNumber);
    rewind(fp);
    while(fread(&temp, sizeof(temp), 1, fp) == 1)
    {
        if(temp.accountNumber == b.accountNumber)
        {
            printf("\nAccount already exists!");
            fclose(fp);
            return;
        }
    }
    printf("Enter Account Holder Name: ");
    scanf(" %49[^\n]", b.name);
    printf("Enter Initial Balance: ");
    scanf("%f", &b.balance);
    if(b.balance < 0)
    {
        printf("\nInvalid initial balance!");
        fclose(fp);
        return;
    }
    fwrite(&b, sizeof(b), 1, fp);
    printf("\nAccount created successfully!");
    fclose(fp);
}
void deposit()
{
    FILE *fp;
    struct Bank b;
    int acc, found = 0;
    float amount;
    fp = fopen("bank.dat", "rb+");
    if(fp == NULL)
    {
        printf("\nNo account records found.");
        return;
    }
    printf("Enter Account Number: ");
    scanf("%d", &acc);
    while(fread(&b, sizeof(b), 1, fp) == 1)
    {
        if(b.accountNumber == acc)
        {
            printf("Enter Deposit Amount: ");
            scanf("%f", &amount);
            if(amount <= 0)
            {
                printf("\nInvalid deposit amount!");
                fclose(fp);
                return;
            }
            b.balance += amount;
            fseek(fp, -((long)sizeof(b)), SEEK_CUR);
            fwrite(&b, sizeof(b), 1, fp);
            printf("\nAmount deposited successfully!");
            printf("\nUpdated Balance: %.2f", b.balance);
            found = 1;
            break;
        }
    }
    if(!found)
        printf("\nAccount not found!");
    fclose(fp);
}
void withdraw()
{
    FILE *fp;
    struct Bank b;
    int acc, found = 0;
    float amount;
    fp = fopen("bank.dat", "rb+");
    if(fp == NULL)
    {
        printf("\nNo account records found.");
        return;
    }
    printf("Enter Account Number: ");
    scanf("%d", &acc);
    while(fread(&b, sizeof(b), 1, fp) == 1)
    {
        if(b.accountNumber == acc)
        {
            printf("Enter Withdrawal Amount: ");
            scanf("%f", &amount);
            if(amount <= 0)
            {
                printf("\nInvalid withdrawal amount!");
            }
            else if(amount > b.balance)
            {
                printf("\nInsufficient Balance!");
            }
            else
            {
                b.balance -= amount;
                fseek(fp, -((long)sizeof(b)), SEEK_CUR);
                fwrite(&b, sizeof(b), 1, fp);
                printf("\nWithdrawal successful!");
                printf("\nRemaining Balance: %.2f", b.balance);
            }
            found = 1;
            break;
        }
    }
    if(!found)
        printf("\nAccount not found!");
    fclose(fp);
}
void balanceEnquiry()
{
    FILE *fp;
    struct Bank b;
    int acc, found = 0;
    fp = fopen("bank.dat", "rb");
    if(fp == NULL)
    {
        printf("\nNo account records found.");
        return;
    }
    printf("Enter Account Number: ");
    scanf("%d", &acc);
    while(fread(&b, sizeof(b), 1, fp) == 1)
    {
        if(b.accountNumber == acc)
        {
            printf("\n===== ACCOUNT DETAILS =====\n");
            printf("Account Number: %d\n", b.accountNumber);
            printf("Account Holder: %s\n", b.name);
            printf("Available Balance: %.2f\n", b.balance);
            found = 1;
            break;
        }
    }
    if(!found)
        printf("\nAccount not found!");
    fclose(fp);
}