#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int main()
{
    int n, capacity;

    printf("Enter number of items: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Number of items must be positive.\n");
        return 1;
    }

    int *weight = malloc(n * sizeof(int));
    int *value = malloc(n * sizeof(int));

    if(weight == NULL || value == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter weights of items:\n");
    for(int i = 0; i < n; i++)
        scanf("%d", &weight[i]);

    printf("Enter values of items:\n");
    for(int i = 0; i < n; i++)
        scanf("%d", &value[i]);

    printf("Enter capacity of knapsack: ");
    scanf("%d", &capacity);

    if(capacity < 0)
    {
        printf("Capacity must be non-negative.\n");
        free(weight);
        free(value);
        return 1;
    }

    int **dp = malloc((n + 1) * sizeof(int *));
    for(int i = 0; i <= n; i++)
        dp[i] = malloc((capacity + 1) * sizeof(int));

    clock_t start = clock();

    for(int i = 0; i <= n; i++)
    {
        for(int w = 0; w <= capacity; w++)
        {
            if(i == 0 || w == 0)
            {
                dp[i][w] = 0;
            }
            else if(weight[i - 1] <= w)
            {
                dp[i][w] = max(
                    value[i - 1] + dp[i - 1][w - weight[i - 1]],
                    dp[i - 1][w]
                );
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    clock_t end = clock();
    double time = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    if(n <= 10 && capacity <= 20)
    {
        printf("\nDP Table:\n");
        for(int i = 0; i <= n; i++)
        {
            for(int w = 0; w <= capacity; w++)
                printf("%3d ", dp[i][w]);
            printf("\n");
        }
    }

    printf("\nMaximum Profit = %d\n", dp[n][capacity]);

    printf("\nSelected Items:\n");
    printf("--------------------------------------------------\n");
    printf("%-10s %-15s %-15s\n", "Item", "Weight", "Value");
    printf("--------------------------------------------------\n");

    int w = capacity;
    int totalWeight = 0;
    int totalValue = 0;

    for(int i = n; i > 0; i--)
    {
        if(dp[i][w] != dp[i - 1][w])
        {
            printf("%-10d %-15d %-15d\n", i, weight[i - 1], value[i - 1]);
            totalWeight += weight[i - 1];
            totalValue += value[i - 1];
            w -= weight[i - 1];
        }
    }

    printf("--------------------------------------------------\n");
    printf("Total Weight Used = %d / %d\n", totalWeight, capacity);
    printf("Total Value       = %d\n", totalValue);
    printf("Execution Time    = %.4f ms\n", time);
    printf("Time Complexity   = O(n * W)\n");
    printf("Space Complexity  = O(n * W)\n");

    for(int i = 0; i <= n; i++)
        free(dp[i]);
    free(dp);
    free(weight);
    free(value);

    return 0;
}
