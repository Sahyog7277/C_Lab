#include <stdio.h>

struct Student
{
    int id;
    char name[50];
    int age;
    char gender[20];
    float marks;
    float attendance;
};

int main()
{
    FILE *fp;
    struct Student s, topper;
    char line[200];

    int count = 0;
    float totalMarks = 0;
    float totalAttendance = 0;
    float highest = -1;
    float lowest = 101;

    fp = fopen("students.csv", "r");

    if (fp == NULL)
    {
        printf("Error opening students.csv\n");
        return 1;
    }

    /* Skip the header */
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%d,%49[^,],%d,%19[^,],%f,%f",
                   &s.id, s.name, &s.age, s.gender,
                   &s.marks, &s.attendance) == 6)
        {
            count++;
            totalMarks += s.marks;
            totalAttendance += s.attendance;

            if (s.marks > highest)
            {
                highest = s.marks;
                topper = s;
            }

            if (s.marks < lowest)
            {
                lowest = s.marks;
            }
        }
    }

    fclose(fp);

    if (count == 0)
    {
        printf("No records found.\n");
        return 0;
    }

    printf("\n--- Dataset Analysis ---\n");
    printf("Number of records  : %d\n", count);
    printf("Average marks      : %.2f\n", totalMarks / count);
    printf("Highest marks      : %.2f\n", highest);
    printf("Lowest marks       : %.2f\n", lowest);
    printf("Average attendance : %.2f\n",
           totalAttendance / count);

    printf("\nStudent with Highest Marks:\n");
    printf("ID         : %d\n", topper.id);
    printf("Name       : %s\n", topper.name);
    printf("Age        : %d\n", topper.age);
    printf("Gender     : %s\n", topper.gender);
    printf("Marks      : %.2f\n", topper.marks);
    printf("Attendance : %.2f\n", topper.attendance);

    return 0;
}