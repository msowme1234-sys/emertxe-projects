#include "apc.h"

void strip_sign(char **op1, char **op2, int *sign1, int *sign2)
{
    *sign1 = 1;
    *sign2 = 1;

    if ((*op1)[0] == '-')
    {
        *sign1 = -1;
        (*op1)++;
    }
    else if ((*op1)[0] == '+')
    {
        (*op1)++;
    }

    if ((*op2)[0] == '-')
    {
        *sign2 = -1;
        (*op2)++;
    }
    else if ((*op2)[0] == '+')
    {
        (*op2)++;
    }
}

int check_digits(char *str)
{
    if (str == NULL || str[0] == '\0')
    {
        return ERR;
    }

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)str[i]))
        {
            return ERR;
        }
    }

    return OK;
}

int build_number(Node **head, Node **tail, char *str)
{
    int i = 0;

    /* Skip leading zeros */
    while (str[i] == '0' && str[i + 1] != '\0')
    {
        i++;
    }

    for (; str[i] != '\0'; i++)
    {
        int digit = str[i] - '0';

        if (add_back(head, tail, digit) == ERR)
        {
            return ERR;
        }
    }

    return OK;
}

int is_all_zero(Node *head)
{
    if (head == NULL)
    {
        return 1;
    }

    while (head != NULL)
    {
        if (head->val != 0)
        {
            return 0;
        }

        head = head->next;
    }

    return 1;
}