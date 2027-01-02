#include <stdio.h>

int my_ispunct(int ch)
{
    // Check if character is printable punctuation
    // ASCII ranges for punctuation:
    // 33–47, 58–64, 91–96, 123–126

    if ((ch >= 33 && ch <= 47) ||
        (ch >= 58 && ch <= 64) ||
        (ch >= 91 && ch <= 96) ||
        (ch >= 123 && ch <= 126))
    {
        return 1;   // punctuation character
    }
    else
    {
        return 0;   // not punctuation
    }
}

int main()
{
    char ch;
    int ret;
    
    printf("Enter the character:");
    scanf("%c", &ch);
    
    ret = my_ispunct(ch);
    /*
        Based on return value, print whether ch is lower case alphabet or not
    */
    
    if (ret)
        printf("Entered character is punctuation character\n");
    else
        printf("Entered character is not punctuation character\n");

    return 0;
}
