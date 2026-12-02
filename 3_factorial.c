#include <stdio.h>
#include <time.h>

long long factorialRecursive(int n)
{
    if(n <= 1)
        return 1;

    return n * factorialRecursive(n - 1);
}

long long factorialIterative(int n)
{
    long long fact = 1;

    for(int i = 1; i <= n; i++)
        fact *= i;

    return fact;
}

int main()
{
    int n;

    printf("Enter value of n: ");
    scanf("%d", &n);

    clock_t start1 = clock();

    long long recursiveResult = factorialRecursive(n);

    clock_t end1 = clock();

    clock_t start2 = clock();

    long long iterativeResult = factorialIterative(n);

    clock_t end2 = clock();

    double recursiveTime =
        ((double)(end1 - start1) / CLOCKS_PER_SEC) * 1000000;

    double iterativeTime =
        ((double)(end2 - start2) / CLOCKS_PER_SEC) * 1000000;

    printf("\nRecursive Method");
    printf("\nFactorial = %lld", recursiveResult);
    printf("\nExecution Time = %.3f microseconds\n", recursiveTime);

    printf("\nIterative Method");
    printf("\nFactorial = %lld", iterativeResult);
    printf("\nExecution Time = %.3f microseconds\n", iterativeTime);

    return 0;
}