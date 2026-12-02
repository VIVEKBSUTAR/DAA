#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for(int j = low; j < high; j++)
    {
        if(arr[j] <= pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);

    return i + 1;
}

void quickSort(int arr[], int low, int high)
{
    if(low < high)
    {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main()
{
    int n, choice;

    printf("Enter size of array: ");
    scanf("%d", &n);

    int *arr = malloc(n * sizeof(int));

    printf("\n1. Random Array");
    printf("\n2. Sorted Array");
    printf("\n3. Reverse Sorted Array");

    printf("\n\nEnter choice: ");
    scanf("%d", &choice);

    srand(time(NULL));

    if(choice == 1)
    {
        for(int i = 0; i < n; i++)
            arr[i] = rand() % 100000;
    }
    else if(choice == 2)
    {
        for(int i = 0; i < n; i++)
            arr[i] = i + 1;
    }
    else if(choice == 3)
    {
        for(int i = 0; i < n; i++)
            arr[i] = n - i;
    }
    else
    {
        printf("Invalid choice.\n");
        free(arr);
        return 1;
    }

    if(n <= 50)
    {
        printf("\nArray before sorting:\n");

        for(int i = 0; i < n; i++)
            printf("%d ", arr[i]);
    }

    clock_t start = clock();

    quickSort(arr, 0, n - 1);

    clock_t end = clock();

    double time =
        ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    if(n <= 50)
    {
        printf("\n\nArray after sorting:\n");

        for(int i = 0; i < n; i++)
            printf("%d ", arr[i]);
    }

    printf("\n\nExecution Time = %.3f ms\n", time);

    free(arr);

    return 0;
}