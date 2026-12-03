#include <stdio.h>
#include <ctype.h>

int main()
{
    FILE *fp;
    int ch;
    int characters = 0;
    int words = 0;
    int lines = 0;
    int digits = 0;
    int alphabets = 0;
    int spaces = 0;
    int special = 0;
    int inWord = 0;
    int lastChar = '\0';

    fp = fopen("input.txt", "r");

    if (fp == NULL)
    {
        printf("Error opening input.txt\n");
        return 1;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        characters++;

        if (isalpha((unsigned char)ch))
            alphabets++;
        else if (isdigit((unsigned char)ch))
            digits++;
        else if (isspace((unsigned char)ch))
        {
            if (ch == ' ')
                spaces++;

            if (ch == '\n')
                lines++;
        }
        else
            special++;

        if (isspace((unsigned char)ch))
            inWord = 0;
        else if (!inWord)
        {
            words++;
            inWord = 1;
        }

        lastChar = ch;
    }

    if (characters > 0 && lastChar != '\n')
        lines++;

    fclose(fp);

    printf("Characters         = %d\n", characters);
    printf("Words              = %d\n", words);
    printf("Lines              = %d\n", lines);
    printf("Digits             = %d\n", digits);
    printf("Alphabets          = %d\n", alphabets);
    printf("Spaces             = %d\n", spaces);
    printf("Special Characters = %d\n", special);

    return 0;
}