#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INF 99999999

int n;
int dist[16][16];
int dp[1 << 16][16];
int parent[1 << 16][16];

int tsp(int mask, int u)
{
    if(mask == (1 << n) - 1)
        return dist[u][0];

    if(dp[mask][u] != -1)
        return dp[mask][u];

    int minCost = INF;
    int bestNext = -1;

    for(int v = 0; v < n; v++)
    {
        if(!(mask & (1 << v)))
        {
            int newCost = dist[u][v] + tsp(mask | (1 << v), v);
            if(newCost < minCost)
            {
                minCost = newCost;
                bestNext = v;
            }
        }
    }

    parent[mask][u] = bestNext;
    return dp[mask][u] = minCost;
}

void printOptimalTour()
{
    printf("\nOptimal Tour Sequence:\n");

    int mask = 1;
    int curr = 0;

    printf("City %d", curr + 1);

    for(int i = 1; i < n; i++)
    {
        int next = parent[mask][curr];
        printf(" -> City %d", next + 1);
        mask |= (1 << next);
        curr = next;
    }

    printf(" -> City 1\n");
}

int main()
{
    int choice;

    printf("1. Enter Custom Cost Matrix");
    printf("\n2. Use Default 4-City Example");
    printf("\n\nEnter choice: ");
    scanf("%d", &choice);

    if(choice == 1)
    {
        printf("Enter number of cities (2 to 16): ");
        scanf("%d", &n);

        if(n < 2 || n > 16)
        {
            printf("Invalid number of cities (must be between 2 and 16).\n");
            return 1;
        }

        printf("Enter cost adjacency matrix (%d x %d):\n", n, n);
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
                scanf("%d", &dist[i][j]);
        }
    }
    else if(choice == 2)
    {
        n = 4;
        int defaultDist[4][4] = {
            { 0, 10, 15, 20 },
            { 10,  0, 35, 25 },
            { 15, 35,  0, 30 },
            { 20, 25, 30,  0 }
        };

        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
                dist[i][j] = defaultDist[i][j];
        }

        printf("\nUsing 4-City Distance Matrix:\n");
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
        {
            dp[i][j] = -1;
            parent[i][j] = -1;
        }
    }

    clock_t start = clock();
    int minCost = tsp(1, 0);
    clock_t end = clock();

    double time = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    printf("\n--------------------------------------------------");
    printf("\nMinimum Cost Tour = %d", minCost);
    printOptimalTour();
    printf("Execution Time    = %.4f ms", time);
    printf("\nTime Complexity   = O(n^2 * 2^n)");
    printf("\nSpace Complexity  = O(n * 2^n)");
    printf("\n--------------------------------------------------\n");

    return 0;
}
