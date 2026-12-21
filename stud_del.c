#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "student.h"
#include <string.h>
static void delete_by_roll(STUDENT **head, int roll)
{
    STUDENT *temp = *head;
    STUDENT *prev = NULL;

    while (temp != NULL)
    {
        if (temp->rollno == roll)
        {
            if (prev == NULL)
                *head = temp->next;
            else
                prev->next = temp->next;

            free(temp);

            printf("Record deleted successfully.\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("Roll number not found.\n");
}

void delete_record(STUDENT **head)
{
    char choice;
    char name[50];
    int roll;
    int count = 0;
    STUDENT *temp;

    if (*head == NULL)
    {
        printf("List is empty.\n");
        return;
    }

    printf("\nR : Delete by roll number\n");
    printf("N : Delete by name\n");
    printf("Enter choice: ");

    if (scanf("%c", &choice) != 1)
        return;

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;

    switch (tolower((unsigned char)choice))
    {
        case 'r':
            if (!read_int("Enter roll number: ", &roll))
                return;

            if (roll <= 0)
            {
                printf("Roll number must be positive.\n");
                return;
            }

            delete_by_roll(head, roll);
            break;

        case 'n':
            if (!read_name(name, sizeof(name)))
                return;

            temp = *head;

            printf("\nMatching records:\n");

            while (temp != NULL)
            {
                if (strcmp(temp->name, name) == 0)
                {
                    printf("Roll: %d  Name: %s  Percentage: %.2f\n",
                           temp->rollno,
                           temp->name,
                           temp->percentage);

                    count++;
                }

                temp = temp->next;
            }

            if (count == 0)
            {
                printf("Student name not found.\n");
                return;
            }

            if (!read_int("Enter roll number to delete: ", &roll))
                return;

            delete_by_roll(head, roll);
            break;

        default:
            printf("Invalid choice.\n");
    }
}


