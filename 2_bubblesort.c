#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bubbleSort(int arr[], int n)
{
    for(int i = 0; i < n - 1; i++)
    {
        int swapped = 0;

        for(int j = 0; j < n - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                swapped = 1;
            }
        }

        if(swapped == 0)
            break;
    }
}

int main()
{
    int n;

    printf("Enter size of array: ");
    scanf("%d", &n);

    int *arr = malloc(n * sizeof(int));

    if(arr == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    srand(time(NULL));

    for(int i = 0; i < n; i++)
        arr[i] = rand() % 1000;

    if(n <= 50)
    {
        printf("\nArray before sorting:\n");
        for(int i = 0; i < n; i++)
            printf("%d ", arr[i]);
    }

    clock_t start = clock();

    bubbleSort(arr, n);

    clock_t end = clock();

    double time = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    if(n <= 50)
    {
        printf("\n\nArray after sorting:\n");
        for(int i = 0; i < n; i++)
            printf("%d ", arr[i]);
    }

    printf("\n\nExecution Time = %.3f ms\n", time);
    printf("Space Complexity = O(1)\n");

    free(arr);

    return 0;
}