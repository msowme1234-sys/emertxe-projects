/*DOCUMENTATION
NAME:sowmeka
DATE:12/05/2026
SAMPLE I/P:Enter the value of N : 7
SAMPLE O/P:Factorial of the given number is 5040
DESCRIPTION:WAP to find factorial of given number using recursion*/
#include <stdio.h>

int main()
{
    static int num;
    static unsigned long long int fact = 1;
    if (fact==1)
     {
        printf("Enter the value of N : ");
        scanf("%d", &num);

        if(num < 0)
        {
            printf("Invalid Input");
            return 0;
        }

        if(num == 0)
        {
            printf("Factorial of the given number is 1");
            return 0;
        }
    }

    fact = fact * num;
    num--;

    if(num > 0)
    {
        main();
    }
    else
    {
        printf("Factorial of the given number is %llu", fact);
    }

    return 0;
}
    