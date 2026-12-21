#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

void sort_records(STUDENT **head)
{
    STUDENT *i, *j;
    int swapped;
    char choice;

    if (*head == NULL || (*head)->next == NULL)
    {
        printf("Not enough records to sort.\n");
        return;
    }

    printf("\nN : Sort by name\n");
    printf("P : Sort by percentage\n");
    printf("Enter choice: ");

    if (scanf("%c", &choice) != 1)
        return;

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;

    choice = tolower((unsigned char)choice);

    if (choice != 'n' && choice != 'p')
    {
        printf("Invalid sorting choice.\n");
        return;
    }

    /* Bubble sort */
    do
    {
        swapped = 0;
        i = *head;

        while (i->next != NULL)
        {
            j = i->next;

            int condition;

            if (choice == 'n')
            {
                condition = strcmp(i->name, j->name) > 0;
            }
            else
            {
                condition = i->percentage < j->percentage;
            }

            if (condition)
            {
                int temp_roll;
                char temp_name[50];
                float temp_percentage;

                temp_roll = i->rollno;
                i->rollno = j->rollno;
                j->rollno = temp_roll;

                strcpy(temp_name, i->name);
                strcpy(i->name, j->name);
                strcpy(j->name, temp_name);

                temp_percentage = i->percentage;
                i->percentage = j->percentage;
                j->percentage = temp_percentage;

                swapped = 1;
            }

            i = i->next;
        }

    } while (swapped);

    if (choice == 'n')
        printf("Records sorted alphabetically by name.\n");
    else
        printf("Records sorted by percentage in descending order.\n");
}


