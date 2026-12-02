#include <stdio.h>
#include <stdlib.h>

struct Edge
{
    int src;
    int dest;
    int weight;
};

struct Subset
{
    int parent;
    int rank;
};

int compareEdges(const void *a, const void *b)
{
    struct Edge *edgeA = (struct Edge *)a;
    struct Edge *edgeB = (struct Edge *)b;
    return (edgeA->weight - edgeB->weight);
}

int find(struct Subset subsets[], int i)
{
    if(subsets[i].parent != i)
        subsets[i].parent = find(subsets, subsets[i].parent);

    return subsets[i].parent;
}

void unionSets(struct Subset subsets[], int x, int y)
{
    int rootX = find(subsets, x);
    int rootY = find(subsets, y);

    if(subsets[rootX].rank < subsets[rootY].rank)
    {
        subsets[rootX].parent = rootY;
    }
    else if(subsets[rootX].rank > subsets[rootY].rank)
    {
        subsets[rootY].parent = rootX;
    }
    else
    {
        subsets[rootY].parent = rootX;
        subsets[rootX].rank++;
    }
}

void kruskalMST(int V, int E, struct Edge edges[])
{
    qsort(edges, E, sizeof(struct Edge), compareEdges);

    struct Subset *subsets = malloc(V * sizeof(struct Subset));
    struct Edge *result = malloc((V - 1) * sizeof(struct Edge));

    for(int v = 0; v < V; v++)
    {
        subsets[v].parent = v;
        subsets[v].rank = 0;
    }

    int edgeCount = 0;
    int i = 0;
    int totalMSTWeight = 0;

    while(edgeCount < V - 1 && i < E)
    {
        struct Edge nextEdge = edges[i++];

        int x = find(subsets, nextEdge.src);
        int y = find(subsets, nextEdge.dest);

        if(x != y)
        {
            result[edgeCount++] = nextEdge;
            totalMSTWeight += nextEdge.weight;
            unionSets(subsets, x, y);
        }
    }

    printf("\n--- Minimum Spanning Tree (Kruskal's Algorithm) ---\n");
    printf("%-10s %-10s %-10s\n", "Source", "Destination", "Weight");
    printf("------------------------------------\n");

    for(i = 0; i < edgeCount; i++)
        printf("%-10d %-10d %-10d\n", result[i].src, result[i].dest, result[i].weight);

    printf("------------------------------------\n");
    printf("Total Weight of MST = %d\n", totalMSTWeight);
    printf("Time Complexity     = O(E log E)\n");
    printf("Space Complexity    = O(V + E)\n");

    free(subsets);
    free(result);
}

int main()
{
    int V, E;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    printf("Enter number of edges: ");
    scanf("%d", &E);

    if(V <= 0 || E <= 0)
    {
        printf("Vertices and edges must be positive.\n");
        return 1;
    }

    struct Edge *edges = malloc(E * sizeof(struct Edge));

    printf("Enter each edge as (source destination weight):\n");
    printf("(Vertices are numbered 0 to %d)\n", V - 1);
    for(int i = 0; i < E; i++)
    {
        scanf("%d %d %d", &edges[i].src, &edges[i].dest, &edges[i].weight);
    }

    kruskalMST(V, E, edges);

    free(edges);
    return 0;
}
