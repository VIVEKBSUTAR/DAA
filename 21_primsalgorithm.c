#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int minKey(int key[], int inMST[], int V)
{
    int min = INT_MAX, minIndex = -1;

    for(int v = 0; v < V; v++)
    {
        if(inMST[v] == 0 && key[v] < min)
        {
            min = key[v];
            minIndex = v;
        }
    }

    return minIndex;
}

void primMST(int **graph, int V)
{
    int *parent = malloc(V * sizeof(int));
    int *key = malloc(V * sizeof(int));
    int *inMST = malloc(V * sizeof(int));

    for(int i = 0; i < V; i++)
    {
        key[i] = INT_MAX;
        inMST[i] = 0;
    }

    key[0] = 0;
    parent[0] = -1;

    for(int count = 0; count < V - 1; count++)
    {
        int u = minKey(key, inMST, V);

        if(u == -1)
            break;

        inMST[u] = 1;

        for(int v = 0; v < V; v++)
        {
            if(graph[u][v] && inMST[v] == 0 && graph[u][v] < key[v])
            {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    int totalMSTWeight = 0;

    printf("\n--- Minimum Spanning Tree (Prim's Algorithm) ---\n");
    printf("%-15s %-10s\n", "Edge", "Weight");
    printf("---------------------------\n");

    for(int i = 1; i < V; i++)
    {
        if(parent[i] != -1)
        {
            printf("%d - %-10d %-10d\n", parent[i], i, graph[i][parent[i]]);
            totalMSTWeight += graph[i][parent[i]];
        }
    }

    printf("---------------------------\n");
    printf("Total Weight of MST = %d\n", totalMSTWeight);
    printf("Time Complexity     = O(V^2)\n");
    printf("Space Complexity    = O(V)\n");

    free(parent);
    free(key);
    free(inMST);
}

int main()
{
    int V;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    if(V <= 0)
    {
        printf("Number of vertices must be positive.\n");
        return 1;
    }

    int **graph = malloc(V * sizeof(int *));
    for(int i = 0; i < V; i++)
        graph[i] = malloc(V * sizeof(int));

    printf("Enter adjacency cost matrix (%d x %d):\n", V, V);
    printf("(Enter 0 if there is no edge between two vertices)\n");

    for(int i = 0; i < V; i++)
    {
        for(int j = 0; j < V; j++)
            scanf("%d", &graph[i][j]);
    }

    primMST(graph, V);

    for(int i = 0; i < V; i++)
        free(graph[i]);
    free(graph);

    return 0;
}
