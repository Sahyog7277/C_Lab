#include <stdio.h>

int main()
{
    FILE *fp;
    char name[50], course[50];
    int roll;
    float marks1, marks2, marks3;

    fp = fopen("notes.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    printf("Enter student name: ");
    scanf(" %[^\n]", name);

    printf("Enter roll number: ");
    scanf("%d", &roll);

    printf("Enter course name: ");
    scanf(" %[^\n]", course);

    printf("Enter marks in three subjects: ");
    scanf("%f %f %f", &marks1, &marks2, &marks3);

    fprintf(fp, "Student Name: %s\n", name);
    fprintf(fp, "Roll Number: %d\n", roll);
    fprintf(fp, "Course: %s\n", course);
    fprintf(fp, "Marks: %.2f %.2f %.2f\n",
            marks1, marks2, marks3);

    fclose(fp);

    printf("Data successfully written to notes.txt\n");

    return 0;
}