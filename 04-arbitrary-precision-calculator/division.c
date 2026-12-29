#include "apc.h"

static void trim_leading(Node **head, Node **tail)
{
    while (*head != NULL && (*head)->val == 0 && *head != *tail)
    {
        Node *dead = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(dead);
    }
}

int big_divide(Node **h1, Node **t1, Node **h2, Node **t2, Node **rh, Node **rt)
{
    if (is_all_zero(*h2))
    {
        return ERR;
    }

    Node *rem_h = NULL, *rem_t = NULL;
    Node *cur = *h1;

    while (cur != NULL)
    {
        if (add_back(&rem_h, &rem_t, cur->val) == ERR)
        {
            return ERR;
        }

        trim_leading(&rem_h, &rem_t);

        int count = 0;

        while (compare_numbers(rem_h, *h2) >= 0)
        {
            Node *diff_h = NULL, *diff_t = NULL;
            int neg = 0;

            if (big_subtract(&rem_h, &rem_t, h2, t2, &diff_h, &diff_t, &neg) == ERR)
            {
                return ERR;
            }

            destroy_number(rem_h);
            rem_h = diff_h;
            rem_t = diff_t;

            count++;
        }

        if (add_back(rh, rt, count) == ERR)
        {
            return ERR;
        }

        cur = cur->next;
    }

    trim_leading(rh, rt);
    destroy_number(rem_h);

    return OK;
}