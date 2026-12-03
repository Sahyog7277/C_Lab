#include <stdio.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};

int main()
{
    FILE *fp;
    struct Student s;
    int searchRoll;
    float newMarks;
    int found = 0;

    fp = fopen("students.dat", "rb+");

    if (fp == NULL)
    {
        printf("Error opening students.dat\n");
        return 1;
    }

    printf("Enter roll number to update: ");
    scanf("%d", &searchRoll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        if (s.roll == searchRoll)
        {
            printf("\nStudent Found\n");
            printf("Name: %s\n", s.name);
            printf("Current Marks: %.2f\n", s.marks);

            printf("Enter new marks: ");
            scanf("%f", &newMarks);

            s.marks = newMarks;

            fseek(fp, -(long)sizeof(struct Student), SEEK_CUR);

            if (fwrite(&s, sizeof(struct Student), 1, fp) != 1)
            {
                printf("Error updating record.\n");
                fclose(fp);
                return 1;
            }

            found = 1;
            printf("Record updated successfully.\n");
            break;
        }
    }

    if (found == 0)
    {
        printf("Student not found.\n");
    }

    fclose(fp);

    return 0;
}