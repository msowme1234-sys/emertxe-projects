/*DOCUMENTATION
NAME:
SAMPLE I/P:Enter a number: 2
SAMPLE O/P:2 is a prime number
DESCRIPTION: WAP to check whether a given number is prime or not using function.  */

#include <stdio.h>

int is_prime(int n);

int main()
{
    int num, result;

    scanf("%d", &num);

    if (num <= 0)
    {
        printf("Invalid input");
        return 0;
    }

    result = is_prime(num);

    if (result == 1)
        printf("%d is a prime number", num);
    else
        printf("%d is not a prime number", num);

    return 0;
}

int is_prime(int n)
{
    int i;

    if (n == 1)
        return 0;

    for (i = 2; i <= n / 2; i++)
    {
        if (n % i == 0)
            return 0;
    }

    return 1;
}
    
