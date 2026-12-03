#include <stdio.h>
#include <ctype.h>

int main()
{
    FILE *fp;
    int ch;
    int characters = 0;
    int words = 0;
    int lines = 0;
    int inWord = 0;
    int lastChar = '\0';

    fp = fopen("no", "r");

    if (fp == NULL)
    {
        printf("Error opening notes.txt\n");
        return 1;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        putchar(ch);
        characters++;

        if (ch == '\n')
            lines++;

        if (isspace((unsigned char)ch))
        {
            inWord = 0;
        }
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

    printf("\n\nNumber of characters = %d\n", characters);
    printf("Number of words = %d\n", words);
    printf("Number of lines = %d\n", lines);

    return 0;
}