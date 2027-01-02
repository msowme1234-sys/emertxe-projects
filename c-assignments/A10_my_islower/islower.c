#include <stdio.h>

int my_islower(char ch)
{
    if (ch >= 'a' && ch <= 'z')
    {
        return 1;
    }

    return 0;
}

int main()
{
    char ch;

    printf("Enter the character:\n");
    scanf("%c", &ch);

    if (my_islower(ch))
    {
        printf("Entered character is lower case alphabet\n");
    }
    else
    {
        printf("Entered character is not lower case alphabet\n");
    }

    return 0;
}