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

int quickSelect(int arr[], int low, int high, int k)
{
    if(low <= high)
    {
        int pi = partition(arr, low, high);

        if(pi == k - 1)
            return arr[pi];

        if(pi > k - 1)
            return quickSelect(arr, low, pi - 1, k);

        return quickSelect(arr, pi + 1, high, k);
    }

    return -1;
}

int main()
{
    int n, k, choice;

    printf("Enter size of array: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Array size must be positive.\n");
        return 1;
    }

    int *arr = malloc(n * sizeof(int));
    if(arr == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("\n1. Enter elements manually");
    printf("\n2. Generate random elements");

    printf("\n\nEnter choice: ");
    scanf("%d", &choice);

    srand(time(NULL));

    if(choice == 1)
    {
        printf("Enter %d elements:\n", n);
        for(int i = 0; i < n; i++)
            scanf("%d", &arr[i]);
    }
    else if(choice == 2)
    {
        for(int i = 0; i < n; i++)
            arr[i] = rand() % 10000;
    }
    else
    {
        printf("Invalid choice.\n");
        free(arr);
        return 1;
    }

    if(n <= 50)
    {
        printf("\nArray elements:\n");
        for(int i = 0; i < n; i++)
            printf("%d ", arr[i]);
        printf("\n");
    }

    printf("\nEnter value of k (1 to %d): ", n);
    scanf("%d", &k);

    if(k < 1 || k > n)
    {
        printf("Invalid value of k! Must be between 1 and %d.\n", n);
        free(arr);
        return 1;
    }

    clock_t start = clock();
    int result = quickSelect(arr, 0, n - 1, k);
    clock_t end = clock();

    double time = ((double)(end - start) / CLOCKS_PER_SEC) * 1000000;

    printf("\n--- Selection Problem Result ---");
    printf("\n%d-th Smallest Element = %d", k, result);
    printf("\nExecution Time        = %.3f microseconds", time);
    printf("\nAverage Time Complexity = O(n)");
    printf("\nWorst Case Complexity   = O(n^2)\n");

    free(arr);
    return 0;
}
