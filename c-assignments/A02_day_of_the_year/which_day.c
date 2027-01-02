/*DOCUMENTATION
NAME:sowmeka
DATE:09.04.2026
SAMPLE I/P:n=9,star_day=2
SAMPLE O/P:The day is tuesday
DESCRIPTION:WAP to find which day of the year*/


#include <stdio.h>

int main()
{
    int n, start_day, day_index;

    printf("Enter the value of 'n' : ");
    scanf("%d", &n);

    if (n <= 0 || n > 365)
    {
        printf("Error: Invalid Input, n value should be > 0 and <= 365\n");
        return 0;
    }

    printf("Choose First Day :\n");
    printf("1. Sunday\n2. Monday\n3. Tuesday\n4. Wednesday\n");
    printf("5. Thursday\n6. Friday\n7. Saturday\n");

    printf("Enter the option to set the first day : ");
    scanf("%d", &start_day);

    if (start_day < 1 || start_day > 7)
    {
        printf("Error: Invalid input, first day should be > 0 and <= 7\n");
        return 0;
    }

    // Calculate day index
    day_index = (start_day + n - 1) % 7;

    if (day_index == 0)
        day_index = 7;

    // Switch case to print day
    switch (day_index)
    {
        case 1:
            printf("The day is Sunday\n");
            break;
        case 2:
            printf("The day is Monday\n");
            break;
        case 3:
            printf("The day is Tuesday\n");
            break;
        case 4:
            printf("The day is Wednesday\n");
            break;
        case 5:
            printf("The day is Thursday\n");
            break;
        case 6:
            printf("The day is Friday\n");
            break;
        case 7:
            printf("The day is Saturday\n");
            break;
    }

    return 0;
}
    
    
    
    
    
