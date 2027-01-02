/*DOCUMENTATION
NAME:SOWMEKA
DATE:13/05/2026
SAMPLE I/P:Enter a number: 8
SAMPLE O/P: 0, 1, 1, 2, 3, 5, 8
DESCRIPTION:WAP to generate fibbonacci numbers using recursion*/
#include <stdio.h>

void positive_fibonacci(int, int, int, int);

int main()
{
    int limit;
    
    printf("Enter the limit : ");
    scanf("%d", &limit);
     if(limit < 0)
    {
        printf("Invalid input");
    }
    else
    {
        positive_fibonacci(limit, 0, 1, 0);
    }

    return 0;
}

void positive_fibonacci(int limit, int a, int b, int sum)
{
    if(a <= limit)
    {
        printf("%d, ", a);

        sum = a + b;

        a = b;

        b = sum;

        positive_fibonacci(limit, a, b, sum);
    }
}
    
