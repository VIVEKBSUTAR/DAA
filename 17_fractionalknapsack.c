#include <stdio.h>
#include <stdlib.h>

struct Item
{
    int id;
    int weight;
    int value;
    double ratio;
};

int compareItems(const void *a, const void *b)
{
    struct Item *itemA = (struct Item *)a;
    struct Item *itemB = (struct Item *)b;

    if(itemB->ratio > itemA->ratio)
        return 1;
    else if(itemB->ratio < itemA->ratio)
        return -1;
    return 0;
}

int max(int a, int b)
{
    return (a > b) ? a : b;
}

void solveFractionalKnapsack(struct Item items[], int n, int capacity)
{
    qsort(items, n, sizeof(struct Item), compareItems);

    double totalProfit = 0.0;
    int remainingCapacity = capacity;

    printf("\n--- Fractional Knapsack (Greedy Strategy) ---\n");
    printf("%-8s %-10s %-10s %-12s %-15s\n", "Item", "Weight", "Value", "Ratio", "Fraction Taken");
    printf("-------------------------------------------------------------\n");

    for(int i = 0; i < n; i++)
    {
        if(remainingCapacity == 0)
            break;

        if(items[i].weight <= remainingCapacity)
        {
            remainingCapacity -= items[i].weight;
            totalProfit += items[i].value;
            printf("%-8d %-10d %-10d %-12.2f %-15.2f (100%%)\n",
                   items[i].id, items[i].weight, items[i].value, items[i].ratio, 1.0);
        }
        else
        {
            double fraction = (double)remainingCapacity / items[i].weight;
            totalProfit += items[i].value * fraction;
            printf("%-8d %-10d %-10d %-12.2f %-15.2f (%.1f%%)\n",
                   items[i].id, items[i].weight, items[i].value, items[i].ratio, fraction, fraction * 100);
            remainingCapacity = 0;
        }
    }

    printf("-------------------------------------------------------------\n");
    printf("Total Maximum Profit (Fractional) = %.2f\n", totalProfit);
}

void solve01Knapsack(struct Item originalItems[], int n, int capacity)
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
            else if(originalItems[i - 1].weight <= w)
                dp[i][w] = max(
                    originalItems[i - 1].value + dp[i - 1][w - originalItems[i - 1].weight],
                    dp[i - 1][w]
                );
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    printf("\n--- 0/1 Knapsack (Dynamic Programming) ---\n");
    printf("%-8s %-10s %-10s\n", "Item", "Weight", "Value");
    printf("-------------------------------\n");

    int w = capacity;
    int total01Weight = 0;

    for(int i = n; i > 0; i--)
    {
        if(dp[i][w] != dp[i - 1][w])
        {
            printf("%-8d %-10d %-10d\n",
                   originalItems[i - 1].id, originalItems[i - 1].weight, originalItems[i - 1].value);
            total01Weight += originalItems[i - 1].weight;
            w -= originalItems[i - 1].weight;
        }
    }

    printf("-------------------------------\n");
    printf("Total Weight Used = %d / %d\n", total01Weight, capacity);
    printf("Total Maximum Profit (0/1) = %d\n", dp[n][capacity]);

    for(int i = 0; i <= n; i++)
        free(dp[i]);
    free(dp);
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

    struct Item *items = malloc(n * sizeof(struct Item));
    struct Item *itemsCopy = malloc(n * sizeof(struct Item));

    printf("Enter weights of items:\n");
    for(int i = 0; i < n; i++)
    {
        items[i].id = i + 1;
        scanf("%d", &items[i].weight);
    }

    printf("Enter values of items:\n");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &items[i].value);
        items[i].ratio = (double)items[i].value / items[i].weight;
        itemsCopy[i] = items[i];
    }

    printf("Enter capacity of knapsack: ");
    scanf("%d", &capacity);

    solveFractionalKnapsack(items, n, capacity);
    solve01Knapsack(itemsCopy, n, capacity);

    printf("\n=== Comparison Analysis ===\n");
    printf("1. Fractional Knapsack allows taking item fractions; Greedy Strategy yields optimal solution in O(n log n).\n");
    printf("2. 0/1 Knapsack requires 0 or 1 choice; Greedy fails due to indivisibility, requiring DP in O(n * W).\n");
    printf("3. Fractional Knapsack profit is always >= 0/1 Knapsack profit.\n");

    free(items);
    free(itemsCopy);

    return 0;
}
