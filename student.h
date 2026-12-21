#ifndef STUDENT_H
#define STUDENT_H

struct student
{
    int rollno;
    char name[50];
    float percentage;
    struct student *next;
};

typedef struct student STUDENT;

/* Add record */
void add_record(STUDENT **head);

/* Delete record */
void delete_record(STUDENT **head);

/* Display records */
void show_records(STUDENT *head);

/* Modify record */
void modify_record(STUDENT *head);

/* Save and load */
void save_records(STUDENT *head);
void load_records(STUDENT **head);

/* Sorting */
void sort_records(STUDENT **head);

/* Reverse */
void reverse_list(STUDENT **head);

/* Delete all */
void delete_all(STUDENT **head);

/* Free memory */
void free_list(STUDENT **head);

/* Input validation helpers */
int read_int(const char *message, int *value);
int read_percentage(float *value);
int read_name(char name[], int size);

#endif


