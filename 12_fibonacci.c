#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long fibonacciRecursive(int n)
{
    if(n <= 1)
        return n;

    return fibonacciRecursive(n - 1) + fibonacciRecursive(n - 2);
}

long long fibonacciDP(int n)
{
    if(n <= 1)
        return n;

    long long *dp = malloc((n + 1) * sizeof(long long));
    if(dp == NULL)
        return -1;

    dp[0] = 0;
    dp[1] = 1;

    for(int i = 2; i <= n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];

    long long result = dp[n];
    free(dp);

    return result;
}

void compareMultipleValues()
{
    int testCases[] = {10, 20, 30, 35, 40};
    int count = sizeof(testCases) / sizeof(testCases[0]);

    printf("\n----------------------------------------------------------------------\n");
    printf("%-6s %-20s %-15s %-15s\n", "n", "Fibonacci Value", "Recursive (ms)", "DP (ms)");
    printf("----------------------------------------------------------------------\n");

    for(int i = 0; i < count; i++)
    {
        int n = testCases[i];

        clock_t start1 = clock();
        long long recAns = fibonacciRecursive(n);
        clock_t end1 = clock();
        (void)recAns;

        clock_t start2 = clock();
        long long dpAns = fibonacciDP(n);
        clock_t end2 = clock();

        double recTime = ((double)(end1 - start1) / CLOCKS_PER_SEC) * 1000;
        double dpTime = ((double)(end2 - start2) / CLOCKS_PER_SEC) * 1000;

        printf("%-6d %-20lld %-15.3f %-15.4f\n", n, dpAns, recTime, dpTime);
    }

    printf("----------------------------------------------------------------------\n");
}

int main()
{
    int choice;

    printf("1. Calculate Fibonacci for a specific n");
    printf("\n2. Compare Execution Times Across Multiple Values");
    printf("\n\nEnter choice: ");
    scanf("%d", &choice);

    if(choice == 1)
    {
        int n;
        printf("Enter value of n (recommended <= 40 for recursion): ");
        scanf("%d", &n);

        if(n < 0)
        {
            printf("n must be non-negative.\n");
            return 1;
        }

        clock_t start1 = clock();
        long long recAns = fibonacciRecursive(n);
        clock_t end1 = clock();
        double recTime = ((double)(end1 - start1) / CLOCKS_PER_SEC) * 1000;

        clock_t start2 = clock();
        long long dpAns = fibonacciDP(n);
        clock_t end2 = clock();
        double dpTime = ((double)(end2 - start2) / CLOCKS_PER_SEC) * 1000;

        printf("\n--- Recursive Method ---");
        printf("\nFibonacci(%d)      = %lld", n, recAns);
        printf("\nExecution Time     = %.4f ms", recTime);
        printf("\nTime Complexity    = O(2^n)");
        printf("\nSpace Complexity   = O(n) call stack\n");

        printf("\n--- Dynamic Programming Method (Tabulation) ---");
        printf("\nFibonacci(%d)      = %lld", n, dpAns);
        printf("\nExecution Time     = %.4f ms", dpTime);
        printf("\nTime Complexity    = O(n)");
        printf("\nSpace Complexity   = O(n) table\n");
    }
    else if(choice == 2)
    {
        compareMultipleValues();
    }
    else
    {
        printf("Invalid choice.\n");
    }

    return 0;
}
