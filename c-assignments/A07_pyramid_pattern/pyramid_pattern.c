/*DOCUMENTATION
NAME:
SAMPLE I/P:Enter the number: 4
SAMPLE O/P:
4
3 4
2 3 4
1 2 3 4
2 3 4
3 4
4
DESCRIPTION:  WAP to print pyramid pattern as shown */

#include <stdio.h>

int main()
{
    int n, i, j;

    // Input
    printf("enter n value");
    scanf("%d", &n);

    //  Top half (including middle row)
    for(i = 1; i <= n; i++)
    {
        for(j = n - i + 1; j <= n; j++)
        {
            printf("%d ", j);
        }
        printf("\n");
    }

    //  Bottom half
    for(i = 2; i <= n; i++)
    {
        for(j = i; j <= n; j++)
        {
            printf("%d ", j);
        }
        printf("\n");
    }

    return 0;
}