#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 4

int solutionCount = 0;

int isSafe(int v, int graph[V][V], int color[], int c)
{
    for(int i = 0; i < V; i++)
    {
        if(graph[v][i] && color[i] == c)
            return 0;
    }
    return 1;
}

void printSolution(int color[])
{
    solutionCount++;
    printf("Solution %-3d: ", solutionCount);
    for(int i = 0; i < V; i++)
        printf("Node %d -> Color %d%s", i, color[i], (i < V - 1) ? " | " : "");
    printf("\n");
}

void graphColoringUtil(int graph[V][V], int m, int color[], int v)
{
    if(v == V)
    {
        printSolution(color);
        return;
    }

    for(int c = 1; c <= m; c++)
    {
        if(isSafe(v, graph, color, c))
        {
            color[v] = c;
            graphColoringUtil(graph, m, color, v + 1);
            color[v] = 0;
        }
    }
}

int main()
{
    int graph[V][V];
    int color[V] = {0};
    int m;

    printf("Graph Coloring Problem for %d Nodes (Backtracking)\n", V);
    printf("Enter the %d x %d adjacency matrix (0 or 1):\n", V, V);

    for(int i = 0; i < V; i++)
    {
        for(int j = 0; j < V; j++)
        {
            if(scanf("%d", &graph[i][j]) != 1)
            {
                printf("Invalid input.\n");
                return 1;
            }
            if(graph[i][j] != 0 && graph[i][j] != 1)
            {
                printf("Adjacency matrix entries must be 0 or 1.\n");
                return 1;
            }
        }
    }

    for(int i = 0; i < V; i++)
    {
        if(graph[i][i] != 0)
        {
            printf("Self-loops are not allowed for graph coloring (diagonal must be 0).\n");
            return 1;
        }
    }

    printf("Enter number of colors (m): ");
    if(scanf("%d", &m) != 1 || m <= 0)
    {
        printf("Number of colors must be a positive integer.\n");
        return 1;
    }

    printf("\n--- Graph Coloring Solutions (m = %d) ---\n", m);

    clock_t start = clock();
    graphColoringUtil(graph, m, color, 0);
    clock_t end = clock();

    double timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    if(solutionCount == 0)
        printf("No valid coloring exists using %d color(s).\n", m);

    printf("\n==================================================\n");
    printf("Total Solutions Found : %d\n", solutionCount);
    printf("Execution Time        : %.4f ms\n", timeMs);
    printf("Time Complexity       : O(m^V)\n");
    printf("Space Complexity      : O(V)\n");
    printf("==================================================\n");

    return 0;
}
