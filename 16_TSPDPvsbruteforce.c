#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INF 99999999

int n;
int dist[15][15];
int dp[1 << 15][15];
long long bruteForceToursChecked = 0;

int tspDP(int mask, int u)
{
    if(mask == (1 << n) - 1)
        return dist[u][0];

    if(dp[mask][u] != -1)
        return dp[mask][u];

    int minCost = INF;

    for(int v = 0; v < n; v++)
    {
        if(!(mask & (1 << v)))
        {
            int newCost = dist[u][v] + tspDP(mask | (1 << v), v);
            if(newCost < minCost)
                minCost = newCost;
        }
    }

    return dp[mask][u] = minCost;
}

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void permuteAndFind(int cities[], int left, int right, int *minCost)
{
    if(left == right)
    {
        bruteForceToursChecked++;
        int currentCost = dist[0][cities[0]];

        for(int i = 0; i < right; i++)
            currentCost += dist[cities[i]][cities[i + 1]];

        currentCost += dist[cities[right]][0];

        if(currentCost < *minCost)
            *minCost = currentCost;

        return;
    }

    for(int i = left; i <= right; i++)
    {
        swap(&cities[left], &cities[i]);
        permuteAndFind(cities, left + 1, right, minCost);
        swap(&cities[left], &cities[i]);
    }
}

int tspBruteForce()
{
    int *cities = malloc((n - 1) * sizeof(int));
    for(int i = 0; i < n - 1; i++)
        cities[i] = i + 1;

    int minCost = INF;
    bruteForceToursChecked = 0;

    permuteAndFind(cities, 0, n - 2, &minCost);

    free(cities);
    return minCost;
}

int main()
{
    int choice;

    printf("Enter number of cities (4 to 10 recommended): ");
    scanf("%d", &n);

    if(n < 3 || n > 12)
    {
        printf("City count must be between 3 and 12 for comparative analysis.\n");
        return 1;
    }

    printf("\n1. Enter distance matrix manually");
    printf("\n2. Generate random symmetric distance matrix");

    printf("\n\nEnter choice: ");
    scanf("%d", &choice);

    srand(time(NULL));

    if(choice == 1)
    {
        printf("Enter %d x %d cost adjacency matrix:\n", n, n);
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
                scanf("%d", &dist[i][j]);
        }
    }
    else if(choice == 2)
    {
        for(int i = 0; i < n; i++)
        {
            dist[i][i] = 0;
            for(int j = i + 1; j < n; j++)
            {
                int d = rand() % 50 + 10;
                dist[i][j] = d;
                dist[j][i] = d;
            }
        }

        printf("\nGenerated %d x %d Cost Matrix:\n", n, n);
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
                printf("%4d ", dist[i][j]);
            printf("\n");
        }
    }
    else
    {
        printf("Invalid choice.\n");
        return 1;
    }

    int totalStates = (1 << n);
    for(int i = 0; i < totalStates; i++)
    {
        for(int j = 0; j < n; j++)
            dp[i][j] = -1;
    }

    clock_t startDP = clock();
    int costDP = tspDP(1, 0);
    clock_t endDP = clock();
    double timeDP = ((double)(endDP - startDP) / CLOCKS_PER_SEC) * 1000;

    clock_t startBF = clock();
    int costBF = tspBruteForce();
    clock_t endBF = clock();
    double timeBF = ((double)(endBF - startBF) / CLOCKS_PER_SEC) * 1000;

    printf("\n======================================================================");
    printf("\n%-25s %-15s %-15s %-15s", "Algorithm", "Min Cost", "Time (ms)", "Complexity");
    printf("\n======================================================================");
    printf("\n%-25s %-15d %-15.4f %-15s", "Dynamic Programming", costDP, timeDP, "O(n^2 * 2^n)");
    printf("\n%-25s %-15d %-15.4f %-15s", "Brute Force", costBF, timeBF, "O(n!)");
    printf("\n======================================================================\n");
    printf("Total Permutations Evaluated by Brute Force: %lld\n", bruteForceToursChecked);

    return 0;
}
