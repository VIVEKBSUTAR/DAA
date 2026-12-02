#include <stdio.h>

int main()
{
    int n, arr[1000];
    int comparisons = 0, shifts = 0;

    printf("Enter size of array: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for(int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    for(int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while(j >= 0)
        {
            comparisons++;

            if(arr[j] > key)
            {
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            }
            else
                break;
        }

        arr[j + 1] = key;
    }

    printf("\nSorted Array:\n");
    for(int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n\nComparisons = %d", comparisons);
    printf("\nShifts = %d\n", shifts);

    return 0;
}
