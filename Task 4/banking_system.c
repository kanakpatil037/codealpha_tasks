
#include <stdio.h>
#include <string.h>

struct Bank
{
    int accountNumber;
    char name[50];
    float balance;
};

// Save account details
void saveAccount(struct Bank b)
{
    FILE *fp = fopen("bank.dat", "wb");

    if(fp == NULL)
    {
        printf("Error saving account details!\n");
        return;
    }

    fwrite(&b, sizeof(struct Bank), 1, fp);
    fclose(fp);
}

// Load account details
int loadAccount(struct Bank *b)
{
    FILE *fp = fopen("bank.dat", "rb");

    if(fp == NULL)
        return 0;

    int result = fread(b, sizeof(struct Bank), 1, fp);

    fclose(fp);

    return result;
}

int main()
{
    struct Bank b;
    int choice;

    if(loadAccount(&b))
    {
        printf("\nWelcome Back, %s!\n", b.name);
        printf("Account details loaded successfully!\n");
    }
    else
    {
        printf("\n===== CREATE BANK ACCOUNT =====\n");

        printf("Enter Account Number: ");
        scanf("%d", &b.accountNumber);

        printf("Enter Account Holder Name: ");
        scanf(" %[^\n]", b.name);

        printf("Enter Initial Balance: ");
        scanf("%f", &b.balance);

        if(b.accountNumber <= 0 || b.balance < 0)
        {
            printf("Invalid account details!\n");
            return 0;
        }

        saveAccount(b);

        printf("\nAccount created successfully!\n");
    }

    do
    {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Deposit Money\n");
        printf("2. Withdraw Money\n");
        printf("3. Balance Enquiry\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            // DEPOSIT
            case 1:
            {
                float amount;

                printf("Enter amount to deposit: ");
                scanf("%f", &amount);

                if(amount > 0)
                {
                    b.balance += amount;

                    saveAccount(b);

                    printf("\nAmount deposited successfully!\n");
                    printf("Updated Balance: %.2f\n", b.balance);
                }
                else
                {
                    printf("Invalid deposit amount!\n");
                }

                break;
            }

            // WITHDRAW
            case 2:
            {
                float amount;

                printf("Enter amount to withdraw: ");
                scanf("%f", &amount);

                if(amount <= 0)
                {
                    printf("Invalid withdrawal amount!\n");
                }
                else if(amount > b.balance)
                {
                    printf("Insufficient balance!\n");
                }
                else
                {
                    b.balance -= amount;

                    saveAccount(b);

                    printf("\nWithdrawal successful!\n");
                    printf("Remaining Balance: %.2f\n", b.balance);
                }

                break;
            }

            // BALANCE ENQUIRY
            case 3:
            {
                printf("\n===== ACCOUNT DETAILS =====\n");
                printf("Account Number: %d\n", b.accountNumber);
                printf("Account Holder: %s\n", b.name);
                printf("Available Balance: %.2f\n", b.balance);

                break;
            }

            // EXIT
            case 4:
                printf("\nThank you for banking with us!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while(choice != 4);

    return 0;
}
