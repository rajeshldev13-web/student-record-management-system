#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "student.h"





/* Delete all records */
void delete_all(STUDENT **head)
{
    STUDENT *temp;

    while (*head != NULL)
    {
        temp = *head;

        *head = (*head)->next;

        free(temp);
    }

    printf("All student records deleted successfully.\n");
}

/* Release remaining memory */
void free_list(STUDENT **head)
{
    STUDENT *temp;

    while (*head != NULL)
    {
        temp = *head;

        *head = (*head)->next;

        free(temp);
    }
}


