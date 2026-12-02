#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int solveKnapsack(int n, int weight[], int value[], int capacity, int *selectedCount, int selectedItems[])
{
    int **dp = malloc((n + 1) * sizeof(int *));
    for(int i = 0; i <= n; i++)
        dp[i] = malloc((capacity + 1) * sizeof(int));

    for(int i = 0; i <= n; i++)
    {
        for(int w = 0; w <= capacity; w++)
        {
            if(i == 0 || w == 0)
                dp[i][w] = 0;
            else if(weight[i - 1] <= w)
                dp[i][w] = max(value[i - 1] + dp[i - 1][w - weight[i - 1]], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    int maxProfit = dp[n][capacity];

    int w = capacity;
    *selectedCount = 0;

    for(int i = n; i > 0; i--)
    {
        if(dp[i][w] != dp[i - 1][w])
        {
            selectedItems[(*selectedCount)++] = i;
            w -= weight[i - 1];
        }
    }

    for(int i = 0; i <= n; i++)
        free(dp[i]);
    free(dp);

    return maxProfit;
}

int main()
{
    int n;

    printf("Enter number of available items: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Number of items must be positive.\n");
        return 1;
    }

    int *weight = malloc(n * sizeof(int));
    int *value = malloc(n * sizeof(int));

    printf("Enter weights of items:\n");
    for(int i = 0; i < n; i++)
        scanf("%d", &weight[i]);

    printf("Enter values of items:\n");
    for(int i = 0; i < n; i++)
        scanf("%d", &value[i]);

    int numCapacities;
    printf("\nEnter number of different capacities to test: ");
    scanf("%d", &numCapacities);

    if(numCapacities <= 0)
    {
        printf("Number of capacities must be positive.\n");
        free(weight);
        free(value);
        return 1;
    }

    int *capacities = malloc(numCapacities * sizeof(int));
    printf("Enter the %d capacities to test:\n", numCapacities);
    for(int i = 0; i < numCapacities; i++)
        scanf("%d", &capacities[i]);

    printf("\n========================================================================================\n");
    printf("%-10s %-12s %-15s %-25s %-15s\n", "Test Case", "Capacity", "Max Profit", "Selected Items", "Time (ms)");
    printf("========================================================================================\n");

    int *selectedItems = malloc(n * sizeof(int));

    for(int t = 0; t < numCapacities; t++)
    {
        int cap = capacities[t];
        int selectedCount = 0;

        clock_t start = clock();
        int profit = solveKnapsack(n, weight, value, cap, &selectedCount, selectedItems);
        clock_t end = clock();

        double time = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

        char itemsStr[100] = "";
        int offset = 0;
        for(int i = selectedCount - 1; i >= 0; i--)
        {
            offset += snprintf(itemsStr + offset, sizeof(itemsStr) - offset, "%d ", selectedItems[i]);
        }
        if(selectedCount == 0)
            snprintf(itemsStr, sizeof(itemsStr), "None");

        printf("%-10d %-12d %-15d %-25s %-15.4f\n", t + 1, cap, profit, itemsStr, time);
    }

    printf("========================================================================================\n");

    free(selectedItems);
    free(capacities);
    free(weight);
    free(value);

    return 0;
}
