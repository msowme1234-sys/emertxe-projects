#include "apc.h"
int add_back(Node **head, Node **tail, int val)
{
    Node *n = malloc(sizeof(Node));
    if (n == NULL)
    {
        return ERR;
    }

    n->val = val;
    n->next = NULL;
    n->prev = NULL;

    if (*head == NULL)
    {
        *head = n;
        *tail = n;
        return OK;
    }
    (*tail)->next = n;
    n->prev = *tail;
    *tail = n;

    return OK;
}

int add_front(Node **head, Node **tail, int val)
{
    Node *n = malloc(sizeof(Node));
    if (n == NULL)
    {
        return ERR;
    }

    n->val = val;
    n->prev = NULL;
    n->next = NULL;

    if (*head == NULL)
    {
        *head = n;
        *tail = n;
        return OK;
    }

    n->next = *head;
    (*head)->prev = n;
    *head = n;

    return OK;
}