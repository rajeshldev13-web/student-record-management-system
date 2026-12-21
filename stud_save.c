#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

/* Structure used only for file storage */
struct student_file
{
    int rollno;
    char name[50];
    float percentage;
};

/* Save records */
void save_records(STUDENT *head)
{
    FILE *fp;
    STUDENT *temp;
    struct student_file record;

    fp = fopen("student.dat", "wb");

    if (fp == NULL)
    {
        printf("Unable to open student.dat for saving.\n");
        return;
    }

    temp = head;

    while (temp != NULL)
    {
        record.rollno = temp->rollno;
        strcpy(record.name, temp->name);
        record.percentage = temp->percentage;

        if (fwrite(&record, sizeof(record), 1, fp) != 1)
        {
            printf("Error while saving records.\n");
            fclose(fp);
            return;
        }

        temp = temp->next;
    }

    fclose(fp);

    printf("Records saved successfully.\n");
}

/* Load records */
void load_records(STUDENT **head)
{
    FILE *fp;
    struct student_file record;
    STUDENT *newnode;
    STUDENT *temp;
    STUDENT *tail = NULL;

    fp = fopen("student.dat", "rb");

    if (fp == NULL)
    {
        printf("No saved records found. Starting empty list.\n");
        return;
    }

    while (fread(&record, sizeof(record), 1, fp) == 1)
    {
        if (record.rollno <= 0 ||
            record.percentage < 0.0f ||
            record.percentage > 100.0f ||
            memchr(record.name, '\0', sizeof(record.name)) == NULL ||
            record.name[0] == '\0')
        {
            printf("Invalid record found in file. Skipping.\n");
            continue;
        }

        /* Check duplicate roll number */
        int duplicate = 0;

        for (temp = *head; temp != NULL; temp = temp->next)
        {
            if (temp->rollno == record.rollno)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
            continue;

        newnode = malloc(sizeof(STUDENT));

        if (newnode == NULL)
        {
            printf("Memory allocation failed while loading.\n");
            break;
        }

        newnode->rollno = record.rollno;
        strcpy(newnode->name, record.name);
        newnode->percentage = record.percentage;
        newnode->next = NULL;

        if (*head == NULL)
        {
            *head = newnode;
            tail = newnode;
        }
        else
        {
            tail->next = newnode;
            tail = newnode;
        }
    }

    fclose(fp);

    printf("Saved records loaded successfully.\n");
}

