#include "apc.h"

int big_add(Node **h1, Node **t1, Node **h2, Node **t2, Node **rh, Node **rt)
{
    int carry = 0;

    Node *p1 = *t1;
    Node *p2 = *t2;
    while (p1 != NULL && p2 != NULL)
    {
        int sum = p1->val + p2->val + carry;

        carry = sum/10;
        int digit = sum % 10;

        if (add_front(rh, rt, digit) == ERR)
        {
            return ERR;
        }

        p1 = p1->prev;
        p2 = p2->prev;
    }
    while (p1 != NULL)
    {
        int sum = p1->val + carry;

        carry = sum/10;
        int digit = sum % 10;

        if (add_front(rh, rt, digit) == ERR)
        {
            return ERR;
        }

        p1 = p1->prev;
    }
    while (p2 != NULL)
    {
        int sum = p2->val + carry;

        carry = sum/10;
        int digit = sum % 10;

        if (add_front(rh, rt, digit) == ERR)
        {
            return ERR;
        }

        p2 = p2->prev;
    }
    if (carry != 0)
    {
        if (add_front(rh, rt, carry) == ERR)
        {
            return ERR;
        }
    }

    return OK;
}