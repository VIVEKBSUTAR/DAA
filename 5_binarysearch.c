#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int binarySearchIterative(int arr[], int n, int key)
{
    int low = 0;
    int high = n - 1;

    while(low <= high)
    {
        int mid = low + (high - low) / 2;

        if(arr[mid] == key)
            return mid;

        if(arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

int binarySearchRecursive(int arr[], int low, int high, int key)
{
    if(low > high)
        return -1;

    int mid = low + (high - low) / 2;

    if(arr[mid] == key)
        return mid;

    if(arr[mid] < key)
        return binarySearchRecursive(arr, mid + 1, high, key);

    return binarySearchRecursive(arr, low, mid - 1, key);
}

int main()
{
    int n, key;

    printf("Enter size of sorted array: ");
    scanf("%d", &n);

    int *arr = malloc(n * sizeof(int));

    for(int i = 0; i < n; i++)
        arr[i] = i + 1;

    printf("Enter element to search: ");
    scanf("%d", &key);

    clock_t start1 = clock();

    int result1 = binarySearchIterative(arr, n, key);

    clock_t end1 = clock();

    clock_t start2 = clock();

    int result2 = binarySearchRecursive(arr, 0, n - 1, key);

    clock_t end2 = clock();

    double iterativeTime =
        ((double)(end1 - start1) / CLOCKS_PER_SEC) * 1000000;

    double recursiveTime =
        ((double)(end2 - start2) / CLOCKS_PER_SEC) * 1000000;

    printf("\nIterative Binary Search");

    if(result1 != -1)
        printf("\nElement found at index %d", result1);
    else
        printf("\nElement not found");

    printf("\nExecution Time = %.3f microseconds\n", iterativeTime);

    printf("\nRecursive Binary Search");

    if(result2 != -1)
        printf("\nElement found at index %d", result2);
    else
        printf("\nElement not found");

    printf("\nExecution Time = %.3f microseconds\n", recursiveTime);

    free(arr);

    return 0;
}