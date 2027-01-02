/*DOCUMENTATION
NAME:
SAMPLE I/P:Enter a number: 6
SAMPLE O/P:Yes, entered number is perfect number
DESCRIPTION:WAP to check if number is perfect or not*/

#include <stdio.h>

int main()

{
    int n, i, sum = 0;

    //printf("Enter a number:\n");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Error : Invalid Input, Enter only positive number");
    }
    else
    {
        for(i = 1; i <= n/2; i++)
        {
            if(n % i == 0)
            {
                sum = sum + i;
            }
        }

        if(sum == n)
        {
            printf("Yes, entered number is perfect number");
        }
        else
        {
            printf("No, entered number is not a perfect number");
        }
    }

    return 0;
}