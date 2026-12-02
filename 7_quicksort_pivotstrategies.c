#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long compFirst = 0;
long long compLast = 0;
long long compRandom = 0;
long long compMedian = 0;

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partitionFirst(int arr[], int low, int high)
{
    int pivot = arr[low];
    int i = low + 1;
    int j = high;

    while(i <= j)
    {
        while(i <= high && arr[i] <= pivot)
        {
            compFirst++;
            i++;
        }
        if(i <= high)
            compFirst++;

        while(j >= low && arr[j] > pivot)
        {
            compFirst++;
            j--;
        }
        if(j >= low)
            compFirst++;

        if(i < j)
            swap(&arr[i], &arr[j]);
    }
    swap(&arr[low], &arr[j]);
    return j;
}

void quickSortFirst(int arr[], int low, int high)
{
    if(low < high)
    {
        int pi = partitionFirst(arr, low, high);
        quickSortFirst(arr, low, pi - 1);
        quickSortFirst(arr, pi + 1, high);
    }
}

int partitionLast(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for(int j = low; j < high; j++)
    {
        compLast++;
        if(arr[j] <= pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSortLast(int arr[], int low, int high)
{
    if(low < high)
    {
        int pi = partitionLast(arr, low, high);
        quickSortLast(arr, low, pi - 1);
        quickSortLast(arr, pi + 1, high);
    }
}

int partitionRandom(int arr[], int low, int high)
{
    int randomIdx = low + rand() % (high - low + 1);
    swap(&arr[randomIdx], &arr[high]);

    int pivot = arr[high];
    int i = low - 1;

    for(int j = low; j < high; j++)
    {
        compRandom++;
        if(arr[j] <= pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSortRandom(int arr[], int low, int high)
{
    if(low < high)
    {
        int pi = partitionRandom(arr, low, high);
        quickSortRandom(arr, low, pi - 1);
        quickSortRandom(arr, pi + 1, high);
    }
}

int getMedianIndex(int arr[], int low, int high)
{
    int mid = low + (high - low) / 2;
    if((arr[low] <= arr[mid] && arr[mid] <= arr[high]) || (arr[high] <= arr[mid] && arr[mid] <= arr[low]))
        return mid;
    else if((arr[mid] <= arr[low] && arr[low] <= arr[high]) || (arr[high] <= arr[low] && arr[low] <= arr[mid]))
        return low;
    else
        return high;
}

int partitionMedian(int arr[], int low, int high)
{
    int medIdx = getMedianIndex(arr, low, high);
    swap(&arr[medIdx], &arr[high]);

    int pivot = arr[high];
    int i = low - 1;

    for(int j = low; j < high; j++)
    {
        compMedian++;
        if(arr[j] <= pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSortMedian(int arr[], int low, int high)
{
    if(low < high)
    {
        int pi = partitionMedian(arr, low, high);
        quickSortMedian(arr, low, pi - 1);
        quickSortMedian(arr, pi + 1, high);
    }
}

int main()
{
    int n, choice;

    printf("Enter size of array: ");
    scanf("%d", &n);

    int *arr = malloc(n * sizeof(int));
    int *arr1 = malloc(n * sizeof(int));
    int *arr2 = malloc(n * sizeof(int));
    int *arr3 = malloc(n * sizeof(int));
    int *arr4 = malloc(n * sizeof(int));

    if(arr == NULL || arr1 == NULL || arr2 == NULL || arr3 == NULL || arr4 == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("\n1. Random Array");
    printf("\n2. Sorted Array");
    printf("\n3. Reverse Sorted Array");
    printf("\n4. Enter Array Elements Manually");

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
    else if(choice == 4)
    {
        printf("Enter %d elements:\n", n);
        for(int i = 0; i < n; i++)
            scanf("%d", &arr[i]);
    }
    else
    {
        printf("Invalid choice.\n");
        free(arr); free(arr1); free(arr2); free(arr3); free(arr4);
        return 1;
    }

    for(int i = 0; i < n; i++)
    {
        arr1[i] = arr[i];
        arr2[i] = arr[i];
        arr3[i] = arr[i];
        arr4[i] = arr[i];
    }

    if(n <= 50)
    {
        printf("\nArray before sorting:\n");
        for(int i = 0; i < n; i++)
            printf("%d ", arr[i]);
        printf("\n");
    }

    clock_t start1 = clock();
    quickSortFirst(arr1, 0, n - 1);
    clock_t end1 = clock();
    double time1 = ((double)(end1 - start1) / CLOCKS_PER_SEC) * 1000;

    clock_t start2 = clock();
    quickSortLast(arr2, 0, n - 1);
    clock_t end2 = clock();
    double time2 = ((double)(end2 - start2) / CLOCKS_PER_SEC) * 1000;

    clock_t start3 = clock();
    quickSortRandom(arr3, 0, n - 1);
    clock_t end3 = clock();
    double time3 = ((double)(end3 - start3) / CLOCKS_PER_SEC) * 1000;

    clock_t start4 = clock();
    quickSortMedian(arr4, 0, n - 1);
    clock_t end4 = clock();
    double time4 = ((double)(end4 - start4) / CLOCKS_PER_SEC) * 1000;

    if(n <= 50)
    {
        printf("\nArray after sorting:\n");
        for(int i = 0; i < n; i++)
            printf("%d ", arr1[i]);
        printf("\n");
    }

    printf("\n-------------------------------------------------------------------");
    printf("\n%-25s %-15s %-15s", "Pivot Strategy", "Comparisons", "Time (ms)");
    printf("\n-------------------------------------------------------------------");
    printf("\n%-25s %-15lld %-15.3f", "1. First Element", compFirst, time1);
    printf("\n%-25s %-15lld %-15.3f", "2. Last Element", compLast, time2);
    printf("\n%-25s %-15lld %-15.3f", "3. Random Element", compRandom, time3);
    printf("\n%-25s %-15lld %-15.3f", "4. Median-of-Three", compMedian, time4);
    printf("\n-------------------------------------------------------------------\n");

    free(arr);
    free(arr1);
    free(arr2);
    free(arr3);
    free(arr4);

    return 0;
}
