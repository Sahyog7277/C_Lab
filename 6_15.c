#include <stdio.h>
#include <string.h>

int main()
{
    FILE *in, *out;
    char word[100], search[50], replace[50];

    in = fopen("input.txt", "r");

    if (in == NULL)
    {
        printf("Error opening input.txt\n");
        return 1;
    }

    out = fopen("output.txt", "w");

    if (out == NULL)
    {
        printf("Error creating output.txt\n");
        fclose(in);
        return 1;
    }

    printf("Enter word to search: ");
    scanf("%49s", search);

    printf("Enter replacement word: ");
    scanf("%49s", replace);

    while (fscanf(in, "%99s", word) == 1)
    {
        if (strcmp(word, search) == 0)
            fprintf(out, "%s ", replace);
        else
            fprintf(out, "%s ", word);
    }

    fclose(in);
    fclose(out);

    printf("Replacement completed successfully.\n");
    printf("Modified text saved in output.txt\n");

    return 0;
}