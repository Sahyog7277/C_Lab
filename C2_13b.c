#include <stdio.h>

int square(int n) {
    return n * n;
}

int cube(int n) {
    return n * n * n;
}

int factorial(int n) {
    int fact = 1, i;

    for(i = 1; i <= n; i++)
        fact *= i;

    return fact;
}

int main() {
    int n, i;
    int (*fun[3])(int) = {square, cube, factorial};

    printf("Enter a number: ");
    scanf("%d", &n);

    printf("Square = %d\n", fun[0](n));
    printf("Cube = %d\n", fun[1](n));
    printf("Factorial = %d\n", fun[2](n));

    return 0;
}