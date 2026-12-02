#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int n;

    printf("Enter total length of the rod: ");
    if(scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Rod length must be a positive integer.\n");
        return 1;
    }

    int *price = malloc(n * sizeof(int));
    int *dp = malloc((n + 1) * sizeof(int));
    int *firstCut = malloc((n + 1) * sizeof(int));

    if(price == NULL || dp == NULL || firstCut == NULL)
    {
        printf("Memory allocation failed.\n");
        free(price);
        free(dp);
        free(firstCut);
        return 1;
    }

    printf("Enter prices for piece lengths 1 to %d:\n", n);
    for(int i = 0; i < n; i++)
    {
        if(scanf("%d", &price[i]) != 1 || price[i] < 0)
        {
            printf("Prices must be non-negative integers.\n");
            free(price);
            free(dp);
            free(firstCut);
            return 1;
        }
    }

    clock_t start = clock();

    dp[0] = 0;
    firstCut[0] = 0;

    for(int i = 1; i <= n; i++)
    {
        int maxRev = -1;
        int bestCut = 0;

        for(int j = 1; j <= i; j++)
        {
            int candidate = price[j - 1] + dp[i - j];
            if(candidate > maxRev)
            {
                maxRev = candidate;
                bestCut = j;
            }
        }

        dp[i] = maxRev;
        firstCut[i] = bestCut;
    }

    clock_t end = clock();
    double timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    printf("\n--- Rod Cutting (Dynamic Programming) ---\n");
    printf("%-12s %-18s %-15s\n", "Length", "Max Revenue", "First Cut");
    printf("---------------------------------------------\n");
    for(int i = 1; i <= n; i++)
        printf("%-12d %-18d %-15d\n", i, dp[i], firstCut[i]);
    printf("---------------------------------------------\n");

    printf("Maximum Revenue for length %d = %d\n", n, dp[n]);
    printf("Optimal Piece Lengths: ");

    int remaining = n;
    while(remaining > 0)
    {
        printf("%d", firstCut[remaining]);
        remaining -= firstCut[remaining];
        if(remaining > 0)
            printf(" + ");
    }
    printf("\n");

    printf("Execution Time  : %.4f ms\n", timeMs);
    printf("Time Complexity : O(n^2)\n");
    printf("Space Complexity: O(n)\n");

    free(price);
    free(dp);
    free(firstCut);

    return 0;
}
