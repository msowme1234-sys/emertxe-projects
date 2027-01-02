/*DOCUMENTATION
NAME:Sowmeka
DATE:13/05/2026
SAMPLE I/P:Enter a number: -8
SAMPLE O/P:0, 1, -1, 2, -3, 5, -8
DESCRIPTION:WAP to generate negative fibbonacci numbers using recursion*/
#include <stdio.h>
#include <stdlib.h>

void negative_fibonacci(int, int, int, int);

int main()
{
    int limit;

    printf("Enter the limit : ");
    scanf("%d", &limit);

    if(limit > 0)
    {
        printf("Invalid input");
    }
    else
    {
        negative_fibonacci(limit, 0, 1, 0);
    }

    return 0;
}

void negative_fibonacci(int limit, int a, int b, int sum)
{
    if(abs(a) <= abs(limit))
    {
        printf("%d", a);

        sum = a - b;

        if(abs(b) <= abs(limit))
        {
            printf(", ");
            negative_fibonacci(limit, b, sum, 0);
        }
    }
}