#include <stdio.h>
#include <stdlib.h>

int allocateArray(int **arr, int n)
{
    int i;

    *arr = (int *)malloc(n * sizeof(int));

    if (*arr == NULL)
        return 0;

    printf("Enter %d elements:\n", n);

    for (i = 0; i < n; i++)
    {
        scanf("%d", &(*arr)[i]);
    }

    return 1;
}

int main()
{
    int *arr = NULL;
    int n, i;

    printf("Enter size of array: ");
    scanf("%d", &n);

    if (!allocateArray(&arr, n))
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Array elements are:\n");

    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    free(arr);
    arr = NULL;

    return 0;
}