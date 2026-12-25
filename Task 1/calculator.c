#include<stdio.h>
int main()
{
    int choice;
    float k,p;
    
    printf("===========SIMPLE CALCULATOR===========\n");
    
    printf("1.Addition\n");
    printf("2.Subtraction\n");
    printf("3.Multiplication\n");
    printf("4.Division\n");
    
    printf("Enter your choice: ");
    scanf("%d",&choice);

    if(choice<1 || choice>4)
    {
        printf("Invalid choice");
        return 0;
    }
    
    printf("Enter the first number(k): ");
    scanf("%f",&k);
    
    printf("Enter second number(p): ");
    scanf("%f",&p);

    switch(choice)
        {
            case 1:
            printf("Result = %.2f",k + p);
            break;

            case 2:
            printf("Result = %.2f",k - p);
            break;
            
            case 3:
            printf("Result = %.2f",k * p);
            break;

            case 4:
            if(p!=0)
            {
                printf("Result = %.2f",k / p);
            }
            else
            {
                 printf("Division by zero is undefined");
            }
            break;

            defaut:
            printf("Invalid choice");
        }
    return 0;
}
