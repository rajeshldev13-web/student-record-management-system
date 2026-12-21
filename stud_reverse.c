#include <stdio.h>
#include "student.h"

void reverse_list(STUDENT **head)
{
    STUDENT *prev = NULL;
    STUDENT *current = *head;
    STUDENT *next = NULL;

    if (*head == NULL)
    {
        printf("List is empty.\n");
        return;
    }

    while (current != NULL)
    {
        next = current->next;

        current->next = prev;

        prev = current;

        current = next;
    }

    *head = prev;

    printf("Linked list reversed successfully.\n");
}


