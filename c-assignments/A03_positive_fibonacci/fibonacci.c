/*DOCUMENTATION
NAME:sowmeka
DATE:13.04.26
SAMPLE I/P:Enter a number: 10
SAMPLE O/P:0 1 1 2 3 5 8
DESCRIPTION: WAP to generate positive Fibonacci numbers*/
#include <stdio.h>

int main()
{
    int n;
    int first = 0, second = 1, next;

    printf("Enter a number: ");
    scanf("%d", &n);

    if (n < 0)
    {
        printf("Invalid input\n");
    }
    else if(n==0)
    printf("%d",n);
    else
    {
        printf("%d %d", first, second);

        for (next = first + second; next <= n; next = first + second)
        {
            printf(" %d", next);

            first = second;
            second = next;
        }
    }

    return 0;
}
