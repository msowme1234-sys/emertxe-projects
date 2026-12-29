#include "apc.h"

int compare_numbers(Node *h1, Node *h2)
{
    int len1 = 0, len2 = 0;
    Node *p;

    for (p = h1; p != NULL; p = p->next)
    {
        len1++;
    }

    for (p = h2; p != NULL; p = p->next)
    {
        len2++;
    }

    if (len1 > len2)
    {
        return 1;
    }
    if (len1 < len2)
    {
        return -1;
    }

    while (h1 != NULL && h2 != NULL)
    {
        if (h1->val > h2->val)
        {
            return 1;
        }
        if (h1->val < h2->val)
        {
            return -1;
        }
        h1 = h1->next;
        h2 = h2->next;
    }

    return 0;
}

int big_subtract(Node **h1, Node **t1, Node **h2, Node **t2, Node **rh, Node **rt, int *neg)
{
    int cmp = compare_numbers(*h1, *h2);

    if (cmp == 0)
    {
        if (add_front(rh, rt, 0) == ERR)
        {
            return ERR;
        }
        *neg = 0;
        return OK;
    }

    Node *big, *small;

    if (cmp > 0)
    {
        *neg = 0;
        big = *t1;
        small = *t2;
    }
    else
    {
        *neg = 1;
        big = *t2;
        small = *t1;
    }

    int borrow = 0;

    while (big != NULL)
    {
        int d1 = big->val - borrow;
        int d2 = (small != NULL) ? small->val : 0;

        if (d1 < d2)
        {
            d1 += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        int digit = d1 - d2;

        if (add_front(rh, rt, digit) == ERR)
        {
            return ERR;
        }

        big = big->prev;

        if (small != NULL)
        {
            small = small->prev;
        }
    }

    while ((*rh) != NULL && (*rh)->val == 0 && *rh != *rt)
    {
        Node *dead = *rh;
        *rh = (*rh)->next;
        (*rh)->prev = NULL;
        free(dead);
    }

    return OK;
}