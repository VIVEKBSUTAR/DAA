#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int compareDesc(const void *a, const void *b)
{
    int coinA = *(const int *)a;
    int coinB = *(const int *)b;

    if(coinB > coinA)
        return 1;
    if(coinB < coinA)
        return -1;
    return 0;
}

int main()
{
    int n, amount;

    printf("Enter number of coin denominations: ");
    if(scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Number of denominations must be a positive integer.\n");
        return 1;
    }

    int *coins = malloc(n * sizeof(int));
    int *usedCount = calloc(n, sizeof(int));

    if(coins == NULL || usedCount == NULL)
    {
        printf("Memory allocation failed.\n");
        free(coins);
        free(usedCount);
        return 1;
    }

    printf("Enter coin denominations:\n");
    for(int i = 0; i < n; i++)
    {
        if(scanf("%d", &coins[i]) != 1 || coins[i] <= 0)
        {
            printf("Each coin denomination must be a positive integer.\n");
            free(coins);
            free(usedCount);
            return 1;
        }
    }

    printf("Enter target amount: ");
    if(scanf("%d", &amount) != 1 || amount < 0)
    {
        printf("Target amount must be non-negative.\n");
        free(coins);
        free(usedCount);
        return 1;
    }

    clock_t start = clock();

    qsort(coins, n, sizeof(int), compareDesc);

    int remaining = amount;
    int totalCoins = 0;

    for(int i = 0; i < n; i++)
    {
        if(remaining == 0)
            break;

        if(coins[i] <= remaining)
        {
            usedCount[i] = remaining / coins[i];
            totalCoins += usedCount[i];
            remaining %= coins[i];
        }
    }

    clock_t end = clock();
    double timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    printf("\n--- Coin Change (Greedy Approach) ---\n");
    printf("%-15s %-12s %-15s\n", "Denomination", "Count", "Subtotal");
    printf("--------------------------------------------\n");

    for(int i = 0; i < n; i++)
    {
        if(usedCount[i] > 0)
        {
            printf("%-15d %-12d %-15d\n",
                   coins[i], usedCount[i], coins[i] * usedCount[i]);
        }
    }

    printf("--------------------------------------------\n");

    if(remaining == 0)
    {
        printf("Minimum number of coins required = %d\n", totalCoins);
    }
    else
    {
        printf("Exact change cannot be made using the greedy approach.\n");
        printf("Coins used so far = %d, Remaining amount = %d\n", totalCoins, remaining);
    }

    printf("Execution Time  : %.4f ms\n", timeMs);
    printf("Time Complexity : O(n log n)\n");
    printf("Space Complexity: O(n)\n");

    free(coins);
    free(usedCount);

    return 0;
}
