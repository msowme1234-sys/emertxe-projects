#include <stdio.h>

int my_isalnum(char ch)
{
    if ((ch >= 'A' && ch <= 'Z') ||
        (ch >= 'a' && ch <= 'z') ||
        (ch >= '0' && ch <= '9'))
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

    if (my_isalnum(ch))
    {
        printf("Entered character is alphanumeric character.\n");
    }
    else
    {
        printf("Entered character is not alphanumeric character.\n");
    }

    return 0;
}