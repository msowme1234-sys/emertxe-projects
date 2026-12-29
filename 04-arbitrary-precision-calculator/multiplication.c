#include "apc.h"

int big_multiply(Node **h1, Node **t1, Node **h2, Node **t2,
                 Node **rh, Node **rt)
{
    Node *p2 = *t2;
    int shift = 0;

    while (p2 != NULL)
    {
        int carry = 0;
        Node *p1 = *t1;

        Node *part_h = NULL;
        Node *part_t = NULL;

        while (p1 != NULL)
        {
            int product = (p1->val * p2->val) + carry;

            carry = product / 10;
            int digit = product % 10;

            if (add_front(&part_h, &part_t, digit) == ERR)
            {
                destroy_number(part_h);
                return ERR;
            }

            p1 = p1->prev;
        }

        if (carry != 0)
        {
            if (add_front(&part_h, &part_t, carry) == ERR)
            {
                destroy_number(part_h);
                return ERR;
            }
        }

        if (pad_zeros(&part_h, &part_t, shift) == ERR)
        {
            destroy_number(part_h);
            return ERR;
        }

        if (*rh == NULL)
        {
            *rh = part_h;
            *rt = part_t;
        }
        else
        {
            Node *sum_h = NULL;
            Node *sum_t = NULL;

            if (big_add(rh, rt, &part_h, &part_t,
                        &sum_h, &sum_t) == ERR)
            {
                destroy_number(part_h);
                return ERR;
            }

            destroy_number(*rh);
            destroy_number(part_h);

            *rh = sum_h;
            *rt = sum_t;
        }

        shift++;
        p2 = p2->prev;
    }

    /*
     * Remove leading zeros from result.
     * Keep one zero if the result is zero.
     */
    while (*rh != NULL && (*rh)->val == 0 && *rh != *rt)
    {
        Node *dead = *rh;
        *rh = (*rh)->next;
        (*rh)->prev = NULL;
        free(dead);
    }

    return OK;
}

int pad_zeros(Node **head, Node **tail, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (add_back(head, tail, 0) == ERR)
        {
            return ERR;
        }
    }

    return OK;
}

void destroy_number(Node *head)
{
    while (head != NULL)
    {
        Node *dead = head;
        head = head->next;
        free(dead);
    }
}