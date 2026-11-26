#include <stdio.h>

int length(char *str) {
    int len = 0;

    while(*str) {
        len++;
        str++;
    }

    return len;
}

void copy(char *source, char *destination) {
    while(*source) {
        *destination = *source;
        source++;
        destination++;
    }

    *destination = '\0';
}

int compare(char *s1, char *s2) {
    while(*s1 && *s1 == *s2) {
        s1++;
        s2++;
    }

    return *s1 - *s2;
}

int main() {
    char str1[100], str2[100], copied[100];
    int (*lenPtr)(char *) = length;
    void (*copyPtr)(char *, char *) = copy;
    int (*comparePtr)(char *, char *) = compare;

    printf("Enter first string: ");
    scanf("%s", str1);

    printf("Enter second string: ");
    scanf("%s", str2);

    printf("Length of first string = %d\n", lenPtr(str1));

    copyPtr(str1, copied);
    printf("Copied string = %s\n", copied);

    if(comparePtr(str1, str2) == 0)
        printf("Strings are equal\n");
    else
        printf("Strings are not equal\n");

    return 0;
}