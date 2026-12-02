#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

void merge(int arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for(int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for(int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while(i < n1 && j < n2)
    {
        if(L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while(i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while(j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void mergeSort(int arr[], int left, int right)
{
    if(left < right)
    {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

void verifyComplexity()
{
    int sizes[] = {10000, 20000, 40000, 80000, 160000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("\n--- Experimental Verification of O(n log n) Complexity ---\n");
    printf("%-10s %-15s %-20s %-20s\n", "n", "Time (ms)", "n * log2(n)", "Time / (n*log2(n))");
    printf("--------------------------------------------------------------------\n");

    for(int s = 0; s < numSizes; s++)
    {
        int n = sizes[s];
        int *arr = malloc(n * sizeof(int));

        for(int i = 0; i < n; i++)
            arr[i] = rand() % 100000;

        clock_t start = clock();
        mergeSort(arr, 0, n - 1);
        clock_t end = clock();

        double timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;
        double nlogn = n * log2((double)n);
        double ratio = (timeMs / nlogn) * 1000000;

        printf("%-10d %-15.3f %-20.0f %-20.4f\n", n, timeMs, nlogn, ratio);

        free(arr);
    }

    printf("--------------------------------------------------------------------\n");
    printf("Observation: The ratio Time / (n * log2(n)) remains approximately constant,\n");
    printf("which experimentally confirms that Merge Sort has O(n log n) time complexity.\n");
}

int main()
{
    int choice;

    printf("1. Sort an Array and Measure Time");
    printf("\n2. Experimentally Verify O(n log n) Complexity");
    printf("\n\nEnter choice: ");
    scanf("%d", &choice);

    srand(time(NULL));

    if(choice == 1)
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

        if(n <= 50)
        {
            printf("Enter %d elements:\n", n);
            for(int i = 0; i < n; i++)
                scanf("%d", &arr[i]);

            printf("\nArray before sorting:\n");
            for(int i = 0; i < n; i++)
                printf("%d ", arr[i]);
        }
        else
        {
            for(int i = 0; i < n; i++)
                arr[i] = rand() % 100000;
        }

        clock_t start = clock();
        mergeSort(arr, 0, n - 1);
        clock_t end = clock();

        double timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

        if(n <= 50)
        {
            printf("\n\nArray after sorting:\n");
            for(int i = 0; i < n; i++)
                printf("%d ", arr[i]);
        }

        printf("\n\nExecution Time = %.3f ms\n", timeMs);
        printf("Time Complexity = O(n log n)\n");
        printf("Space Complexity = O(n)\n");

        free(arr);
    }
    else if(choice == 2)
    {
        verifyComplexity();
    }
    else
    {
        printf("Invalid choice.\n");
    }

    return 0;
}
