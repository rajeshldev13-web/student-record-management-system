#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "student.h"

/* Read integer safely */
int read_int(const char *message, int *value)
{
    char buffer[100];
    char *end;
    long num;

    printf("%s", message);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        return 0;

    errno = 0;
    num = strtol(buffer, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (end == buffer || *end != '\0' ||
        errno == ERANGE || num < -2147483647L - 1 ||
        num > 2147483647L)
    {
        printf("Invalid integer input.\n");
        return 0;
    }

    *value = (int)num;
    return 1;
}

/* Read and validate percentage */
int read_percentage(float *value)
{
    char buffer[100];
    char *end;
    float num;

    printf("Enter percentage: ");

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        return 0;

    errno = 0;
    num = strtof(buffer, &end);

    while (isspace((unsigned char)*end))
        end++;

    if (end == buffer || *end != '\0' ||
        errno == ERANGE || num < 0.0f || num > 100.0f)
    {
        printf("Invalid percentage. Enter 0 to 100.\n");
        return 0;
    }

    *value = num;
    return 1;
}

/* Read non-empty student name */
int read_name(char name[], int size)
{
    char buffer[200];
    size_t len;

    printf("Enter student name: ");

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        return 0;

    len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n')
        buffer[--len] = '\0';
    else
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
        printf("Name is too long.\n");
        return 0;
    }

    /* Remove leading and trailing spaces */
    char *start = buffer;

    while (isspace((unsigned char)*start))
        start++;

    len = strlen(start);

    while (len > 0 && isspace((unsigned char)start[len - 1]))
        start[--len] = '\0';

    if (len == 0 || len >= (size_t)size)
    {
        printf("Invalid name. Maximum 49 characters allowed.\n");
        return 0;
    }

    strcpy(name, start);
    return 1;
}

int main(void)
{
    STUDENT *head = NULL;
    char choice;
    char exit_choice;

    /* Load previously saved records */
    load_records(&head);

    while (1)
    {
        printf("\n******** STUDENT RECORD MENU ********\n");
        printf("a/A : Add new record\n");
        printf("d/D : Delete a record\n");
        printf("s/S : Show the list\n");
        printf("m/M : Modify a record\n");
        printf("v/V : Save records\n");
        printf("e/E : Exit\n");
        printf("t/T : Sort the list\n");
        printf("l/L : Delete all records\n");
        printf("r/R : Reverse the list\n");
        printf("Enter your choice: ");

        if (scanf("%c", &choice) != 1)
            break;

        /* Consume remaining input */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        switch (tolower((unsigned char)choice))
        {
            case 'a':
                add_record(&head);
                break;

            case 'd':
                delete_record(&head);
                break;

            case 's':
                show_records(head);
                break;

            case 'm':
                modify_record(head);
                break;

            case 'v':
                save_records(head);
                break;

            case 't':
                sort_records(&head);
                break;

            case 'l':
                delete_all(&head);
                break;

            case 'r':
                reverse_list(&head);
                break;

            case 'e':
                printf("\nS : Save and exit\n");
                printf("E : Exit without saving\n");
                printf("Enter choice: ");

                if (scanf("%c", &exit_choice) != 1)
                {
                    free_list(&head);
                    return 0;
                }

                while ((ch = getchar()) != '\n' && ch != EOF)
                    ;

                if (tolower((unsigned char)exit_choice) == 's')
                {
                    save_records(head);
                }
                else if (tolower((unsigned char)exit_choice) != 'e')
                {
                    printf("Invalid exit choice.\n");
                    break;
                }

                free_list(&head);
                printf("Memory released. Program terminated.\n");
                return 0;

            default:
                printf("Invalid menu choice.\n");
        }
    }

    free_list(&head);
    return 0;
}


