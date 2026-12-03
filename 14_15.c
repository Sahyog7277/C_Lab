#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Student
{
    int id;
    char name[50];
    int age;
    char gender[20];
    float marks;
    float attendance;
    int missingMarks;
};

int main()
{
    FILE *fp, *out, *report;

    struct Student students[MAX];
    char line[200];

    int count = 0;
    int original = 0;
    int duplicates = 0;
    int invalid = 0;
    int corrected = 0;
    int i, j;

    float totalMarks = 0;
    int validMarksCount = 0;
    float averageMarks;

    fp = fopen("students.csv", "r");

    if (fp == NULL)
    {
        printf("Error opening students.csv\n");
        return 1;
    }

    /* Skip header */
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        struct Student s;
        char marksText[20];
        int duplicate = 0;

        /* Remove blank lines */
        if (line[0] == '\n' || line[0] == '\r')
            continue;

        original++;

        if (sscanf(line,
                   "%d,%49[^,],%d,%19[^,],%19[^,],%f",
                   &s.id,
                   s.name,
                   &s.age,
                   s.gender,
                   marksText,
                   &s.attendance) != 6)
        {
            invalid++;
            continue;
        }

        /* Check duplicate ID */
        for (j = 0; j < count; j++)
        {
            if (students[j].id == s.id)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            duplicates++;
            continue;
        }

        /* Check missing marks */
        if (strlen(marksText) == 0)
        {
            s.missingMarks = 1;
            s.marks = 0;
        }
        else
        {
            s.missingMarks = 0;
            s.marks = atof(marksText);
        }

        /* Check invalid values */
        if ((!s.missingMarks &&
             (s.marks < 0 || s.marks > 100)) ||
            s.attendance < 0 ||
            s.attendance > 100)
        {
            invalid++;
            continue;
        }

        if (!s.missingMarks)
        {
            totalMarks += s.marks;
            validMarksCount++;
        }

        students[count] = s;
        count++;
    }

    fclose(fp);

    /* Calculate average marks */
    if (validMarksCount > 0)
        averageMarks = totalMarks / validMarksCount;
    else
        averageMarks = 0;

    /* Replace missing marks */
    for (i = 0; i < count; i++)
    {
        if (students[i].missingMarks)
        {
            students[i].marks = averageMarks;
            students[i].missingMarks = 0;
            corrected++;
        }
    }

    /* Create cleaned CSV */
    out = fopen("cleaned_students.csv", "w");

    if (out == NULL)
    {
        printf("Error creating cleaned_students.csv\n");
        return 1;
    }

    fprintf(out,
            "ID,Name,Age,Gender,Marks,Attendance\n");

    for (i = 0; i < count; i++)
    {
        fprintf(out,
                "%d,%s,%d,%s,%.2f,%.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gender,
                students[i].marks,
                students[i].attendance);
    }

    fclose(out);

    /* Generate report */
    report = fopen("report.txt", "w");

    if (report == NULL)
    {
        printf("Error creating report.txt\n");
        return 1;
    }

    fprintf(report, "Dataset Cleaning Report\n");
    fprintf(report, "Original records  : %d\n", original);
    fprintf(report, "Duplicate records : %d\n", duplicates);
    fprintf(report, "Invalid records   : %d\n", invalid);
    fprintf(report, "Corrected records : %d\n", corrected);
    fprintf(report, "Final records     : %d\n", count);

    fclose(report);

    printf("\nDataset preprocessing completed.\n");

    printf("\n--- Cleaning Report ---\n");
    printf("Original records  : %d\n", original);
    printf("Duplicate records : %d\n", duplicates);
    printf("Invalid records   : %d\n", invalid);
    printf("Corrected records : %d\n", corrected);
    printf("Final records     : %d\n", count);

    printf("\nCleaned data saved in cleaned_students.csv\n");
    printf("Report saved in report.txt\n");

    return 0;
}