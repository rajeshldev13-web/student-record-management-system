#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "student.h"

void modify_record(STUDENT *head)
{
    STUDENT *temp;
    char choice;
    char name[50];
    int roll, count = 0;
    float percentage;

    if (head == NULL)
    {
        printf("List is empty.\n");
        return;
    }

    printf("\nR : Search by roll number\n");
    printf("N : Search by name\n");
    printf("P : Search by percentage\n");
    printf("Enter choice: ");

    if (scanf("%c", &choice) != 1)
        return;

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;

    temp = head;

    switch (tolower((unsigned char)choice))
    {
        case 'r':
            if (!read_int("Enter roll number: ", &roll))
                return;

            while (temp != NULL)
            {
                if (temp->rollno == roll)
                    break;

                temp = temp->next;
            }
            break;

        case 'n':
            if (!read_name(name, sizeof(name)))
                return;

            printf("\nMatching records:\n");

            while (temp != NULL)
            {
                if (strcmp(temp->name, name) == 0)
                {
                    printf("Roll: %d Name: %s Percentage: %.2f\n",
                           temp->rollno,
                           temp->name,
                           temp->percentage);
                    count++;
                }

                temp = temp->next;
            }

            if (count == 0)
            {
                printf("Name not found.\n");
                return;
            }

            if (!read_int("Enter roll number to modify: ", &roll))
                return;

            temp = head;

            while (temp != NULL && temp->rollno != roll)
                temp = temp->next;

            if (temp != NULL && strcmp(temp->name, name) != 0)
                temp = NULL;

            break;

        case 'p':
            if (!read_percentage(&percentage))
                return;

            printf("\nMatching records:\n");

            while (temp != NULL)
            {
                if (fabsf(temp->percentage - percentage) < 0.005f)
                {
                    printf("Roll: %d Name: %s Percentage: %.2f\n",
                           temp->rollno,
                           temp->name,
                           temp->percentage);
                    count++;
                }

                temp = temp->next;
            }

            if (count == 0)
            {
                printf("Percentage not found.\n");
                return;
            }

            if (!read_int("Enter roll number to modify: ", &roll))
                return;

            temp = head;

            while (temp != NULL && temp->rollno != roll)
                temp = temp->next;

            if (temp != NULL &&
                fabsf(temp->percentage - percentage) >= 0.005f)
                temp = NULL;

            break;

        default:
            printf("Invalid choice.\n");
            return;
    }

    if (temp == NULL)
    {
        printf("Record not found.\n");
        return;
    }

    printf("\nCurrent student details:\n");
    printf("Roll Number : %d\n", temp->rollno);
    printf("Name        : %s\n", temp->name);
    printf("Percentage  : %.2f\n", temp->percentage);

    printf("\nEnter updated details:\n");

    if (!read_name(name, sizeof(name)))
        return;

    if (!read_percentage(&percentage))
        return;

    strcpy(temp->name, name);
    temp->percentage = percentage;

    printf("Record modified successfully.\n");
}

