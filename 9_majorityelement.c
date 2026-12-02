#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int majorityElementCounting(int arr[], int n)
{
    for(int i = 0; i < n; i++)
    {
        int count = 0;

        for(int j = 0; j < n; j++)
        {
            if(arr[i] == arr[j])
                count++;
        }

        if(count > n / 2)
            return arr[i];
    }

    return -1;
}

int countInRange(int arr[], int num, int low, int high)
{
    int count = 0;
    for(int i = low; i <= high; i++)
    {
        if(arr[i] == num)
            count++;
    }
    return count;
}

int majorityElementDivideConquer(int arr[], int low, int high)
{
    if(low == high)
        return arr[low];

    int mid = low + (high - low) / 2;

    int leftMajority = majorityElementDivideConquer(arr, low, mid);
    int rightMajority = majorityElementDivideConquer(arr, mid + 1, high);

    if(leftMajority == rightMajority)
        return leftMajority;

    int leftCount = 0;
    int rightCount = 0;

    if(leftMajority != -1)
        leftCount = countInRange(arr, leftMajority, low, high);

    if(rightMajority != -1)
        rightCount = countInRange(arr, rightMajority, low, high);

    int length = high - low + 1;

    if(leftCount > length / 2)
        return leftMajority;

    if(rightCount > length / 2)
        return rightMajority;

    return -1;
}

int main()
{
    int n, choice;

    printf("Enter size of array: ");
    scanf("%d", &n);

    int *arr = malloc(n * sizeof(int));
    if(arr == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("\n1. Enter elements manually");
    printf("\n2. Generate random array with majority element");
    printf("\n3. Generate purely random array");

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
        int majorityVal = rand() % 50 + 1;
        for(int i = 0; i < n; i++)
        {
            if(i <= n / 2 + 1)
                arr[i] = majorityVal;
            else
                arr[i] = rand() % 50 + 1;
        }

        for(int i = n - 1; i > 0; i--)
        {
            int j = rand() % (i + 1);
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    else if(choice == 3)
    {
        for(int i = 0; i < n; i++)
            arr[i] = rand() % 50 + 1;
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

    clock_t start1 = clock();
    int resultDC = majorityElementDivideConquer(arr, 0, n - 1);
    clock_t end1 = clock();
    double timeDC = ((double)(end1 - start1) / CLOCKS_PER_SEC) * 1000000;

    clock_t start2 = clock();
    int resultCount = majorityElementCounting(arr, n);
    clock_t end2 = clock();
    double timeCount = ((double)(end2 - start2) / CLOCKS_PER_SEC) * 1000000;

    printf("\n--- Divide and Conquer Method ---");
    if(resultDC != -1)
        printf("\nMajority Element = %d", resultDC);
    else
        printf("\nNo Majority Element found");
    printf("\nTime Complexity  = O(n log n)");
    printf("\nExecution Time   = %.3f microseconds\n", timeDC);

    printf("\n--- Simple Counting Method (Brute Force) ---");
    if(resultCount != -1)
        printf("\nMajority Element = %d", resultCount);
    else
        printf("\nNo Majority Element found");
    printf("\nTime Complexity  = O(n^2)");
    printf("\nExecution Time   = %.3f microseconds\n", timeCount);

    free(arr);
    return 0;
}
