#include <stdio.h>

int is_xdigit(int ch)
{
    // Check for hexadecimal digit:
    // '0'-'9', 'a'-'f', 'A'-'F'
    
    if ((ch >= '0' && ch <= '9') ||
        (ch >= 'a' && ch <= 'f') ||
        (ch >= 'A' && ch <= 'F'))
    {
        return 1;   // hexadecimal digit
    }
    else
    {
        return 0;   // not hexadecimal digit
    }
}

int main()
{
    char ch;
    short ret;
    
    printf("Enter a character: ");
    scanf("%c", &ch);
    
    ret = is_xdigit(ch);
    
    /* Based on the return value of the function print the message */
    
    if (ret)
        printf("Entered character is an hexadecimal digit\n");
    else
        printf("Entered character is not an hexadecimal digit\n");
    
    return 0;
    
}

