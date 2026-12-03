#include <stdio.h>
#include <string.h>

int main()
{
    FILE *fp;
    char line[200];
    char longest[200] = "";
    int lineNo = 1;
    int longestLineNo = 0;

    fp = fopen("story.txt", "r");

    if (fp == NULL)
    {
        printf("Error opening story.txt\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        printf("%d: %s", lineNo, line);

        if (strlen(line) > strlen(longest))
        {
            strcpy(longest, line);
            longestLineNo = lineNo;
        }

        lineNo++;
    }

    fclose(fp);

    printf("\nLongest line is line %d:\n%s", longestLineNo, longest);

    return 0;
}