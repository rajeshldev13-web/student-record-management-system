#include <stdio.h>
#include <stdlib.h>
#include "student.h"
#include <string.h>
void add_record(STUDENT **head)
{
    STUDENT *newnode, *temp;
    int roll = 1;
    int found;
    char name[50];
    float percentage;

    /* Find smallest unused positive roll number */
    while (1)
    {
        found = 0;
        temp = *head;

        while (temp != NULL)
        {
            if (temp->rollno == roll)
            {
                found = 1;
                break;
            }

            temp = temp->next;
        }

        if (found == 0)
            break;

        roll++;
    }

    if (!read_name(name, sizeof(name)))
        return;

    if (!read_percentage(&percentage))
        return;

    /* Allocate memory dynamically */
    newnode = (STUDENT *)malloc(sizeof(STUDENT));

    if (newnode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    newnode->rollno = roll;

    /* Copy student details */
    strcpy(newnode->name, name);
    newnode->percentage = percentage;
    newnode->next = NULL;

    /* Insert at end */
    if (*head == NULL)
    {
        *head = newnode;
    }
    else
    {
        temp = *head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newnode;
    }

    printf("\nStudent record added successfully.\n");
    printf("Assigned Roll Number: %d\n", roll);
}

