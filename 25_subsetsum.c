#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int n, target;

    printf("Enter number of elements in the set: ");
    if(scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Number of elements must be a positive integer.\n");
        return 1;
    }

    int *arr = malloc(n * sizeof(int));
    if(arr == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d non-negative integers:\n", n);
    for(int i = 0; i < n; i++)
    {
        if(scanf("%d", &arr[i]) != 1 || arr[i] < 0)
        {
            printf("Elements must be non-negative integers.\n");
            free(arr);
            return 1;
        }
    }

    printf("Enter target sum: ");
    if(scanf("%d", &target) != 1 || target < 0)
    {
        printf("Target sum must be non-negative.\n");
        free(arr);
        return 1;
    }

    int **dp = malloc((n + 1) * sizeof(int *));
    if(dp == NULL)
    {
        printf("Memory allocation failed.\n");
        free(arr);
        return 1;
    }

    for(int i = 0; i <= n; i++)
    {
        dp[i] = malloc((target + 1) * sizeof(int));
        if(dp[i] == NULL)
        {
            printf("Memory allocation failed.\n");
            for(int k = 0; k < i; k++)
                free(dp[k]);
            free(dp);
            free(arr);
            return 1;
        }
    }

    clock_t start = clock();

    for(int i = 0; i <= n; i++)
        dp[i][0] = 1;

    for(int s = 1; s <= target; s++)
        dp[0][s] = 0;

    for(int i = 1; i <= n; i++)
    {
        for(int s = 1; s <= target; s++)
        {
            if(arr[i - 1] <= s)
                dp[i][s] = dp[i - 1][s] || dp[i - 1][s - arr[i - 1]];
            else
                dp[i][s] = dp[i - 1][s];
        }
    }

    clock_t end = clock();
    double timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    if(n <= 10 && target <= 20)
    {
        printf("\nDP Table (1 = True, 0 = False):\n");
        for(int i = 0; i <= n; i++)
        {
            for(int s = 0; s <= target; s++)
                printf("%2d ", dp[i][s]);
            printf("\n");
        }
    }

    printf("\n--- Subset Sum (Dynamic Programming) ---\n");
    if(dp[n][target])
    {
        printf("Subset with sum %d EXISTS.\n", target);
        printf("One valid subset: { ");

        int s = target;
        for(int i = n; i > 0 && s > 0; i--)
        {
            if(!dp[i - 1][s])
            {
                printf("%d ", arr[i - 1]);
                s -= arr[i - 1];
            }
        }
        printf("}\n");
    }
    else
    {
        printf("Subset with sum %d DOES NOT EXIST.\n", target);
    }

    printf("Execution Time  : %.4f ms\n", timeMs);
    printf("Time Complexity : O(n * sum)\n");
    printf("Space Complexity: O(n * sum)\n");

    for(int i = 0; i <= n; i++)
        free(dp[i]);
    free(dp);
    free(arr);

    return 0;
}
