#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct MinMax
{
    int min;
    int max;
};

long long dcComparisons = 0;
long long linearComparisons = 0;

struct MinMax findMinMaxDC(int arr[], int low, int high)
{
    struct MinMax result, left, right;

    if(low == high)
    {
        result.min = arr[low];
        result.max = arr[low];
        return result;
    }

    if(high == low + 1)
    {
        dcComparisons++;
        if(arr[low] < arr[high])
        {
            result.min = arr[low];
            result.max = arr[high];
        }
        else
        {
            result.min = arr[high];
            result.max = arr[low];
        }
        return result;
    }

    int mid = low + (high - low) / 2;

    left = findMinMaxDC(arr, low, mid);
    right = findMinMaxDC(arr, mid + 1, high);

    dcComparisons++;
    if(left.min < right.min)
        result.min = left.min;
    else
        result.min = right.min;

    dcComparisons++;
    if(left.max > right.max)
        result.max = left.max;
    else
        result.max = right.max;

    return result;
}

struct MinMax findMinMaxLinear(int arr[], int n)
{
    struct MinMax result;

    result.min = arr[0];
    result.max = arr[0];

    for(int i = 1; i < n; i++)
    {
        linearComparisons++;
        if(arr[i] < result.min)
        {
            result.min = arr[i];
        }
        else
        {
            linearComparisons++;
            if(arr[i] > result.max)
                result.max = arr[i];
        }
    }

    return result;
}

int main()
{
    int n, choice;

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

    dcComparisons = 0;
    clock_t start1 = clock();
    struct MinMax dcResult = findMinMaxDC(arr, 0, n - 1);
    clock_t end1 = clock();
    double timeDC = ((double)(end1 - start1) / CLOCKS_PER_SEC) * 1000000;

    linearComparisons = 0;
    clock_t start2 = clock();
    struct MinMax linearResult = findMinMaxLinear(arr, n);
    clock_t end2 = clock();
    double timeLinear = ((double)(end2 - start2) / CLOCKS_PER_SEC) * 1000000;

    printf("\n--- Divide and Conquer Method ---");
    printf("\nMinimum Element = %d", dcResult.min);
    printf("\nMaximum Element = %d", dcResult.max);
    printf("\nActual Comparisons = %lld", dcComparisons);
    printf("\nTheoretical Formula = 3n/2 - 2 (approx %d)", (3 * n / 2) - 2);
    printf("\nExecution Time  = %.3f microseconds\n", timeDC);

    printf("\n--- Standard Linear Method ---");
    printf("\nMinimum Element = %d", linearResult.min);
    printf("\nMaximum Element = %d", linearResult.max);
    printf("\nActual Comparisons = %lld", linearComparisons);
    printf("\nTheoretical Worst Case = 2n - 2 (%d)", 2 * n - 2);
    printf("\nExecution Time  = %.3f microseconds\n", timeLinear);

    free(arr);
    return 0;
}
