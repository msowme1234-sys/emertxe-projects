#include "apc.h"

void show_number(Node *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    while (head != NULL)
    {
        printf("%d", head->val);
        head = head->next;
    }

    printf("\n");
}