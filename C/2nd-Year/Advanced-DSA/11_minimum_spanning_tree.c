/*
 * Program : Minimum spanning tree: Prim and Kruskal
 * Idea    : Prim grows one tree. Kruskal takes the cheapest edge that does not make a cycle.
 * Time    : Prim O(V^2), Kruskal O(E log E)
 */

#include <stdio.h>
#define V 5
#define INF 9999

int graph[V][V] = {                 // 0 = no edge
    {0, 2, 0, 6, 0},
    {2, 0, 3, 8, 5},
    {0, 3, 0, 0, 7},
    {6, 8, 0, 0, 9},
    {0, 5, 7, 9, 0}
};

void prim()
{
    int key[V], parent[V], in_tree[V] = {0}, total = 0;
    for (int i = 0; i < V; i++)
        key[i] = INF;               // cheapest edge that reaches vertex i
    key[0] = 0;
    parent[0] = -1;

    printf("Prim:\n");
    for (int round = 0; round < V; round++)
    {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!in_tree[i] && (u == -1 || key[i] < key[u]))
                u = i;
        in_tree[u] = 1;
        total += key[u];
        if (parent[u] != -1)
            printf("  %d - %d  cost %d\n", parent[u], u, key[u]);

        for (int v = 0; v < V; v++)
            if (graph[u][v] && !in_tree[v] && graph[u][v] < key[v])
            {
                key[v] = graph[u][v];
                parent[v] = u;
            }
    }
    printf("  Total = %d\n", total);
}

int group[V];                       // vertices in the same tree share a group

int find(int x)
{
    while (group[x] != x)
        x = group[x];
    return x;
}

void kruskal()
{
    int total = 0, edges = 0;
    for (int i = 0; i < V; i++)
        group[i] = i;               // every vertex starts alone

    printf("Kruskal:\n");
    while (edges < V - 1)
    {
        int a = 0, b = 0, min = INF;
        // cheapest edge that joins two DIFFERENT groups (so no cycle)
        for (int i = 0; i < V; i++)
            for (int j = i + 1; j < V; j++)
                if (graph[i][j] && graph[i][j] < min && find(i) != find(j))
                {
                    min = graph[i][j];
                    a = i;
                    b = j;
                }
        printf("  %d - %d  cost %d\n", a, b, min);
        group[find(a)] = find(b);   // join the two groups
        total += min;
        edges++;
    }
    printf("  Total = %d\n", total);
}

int main()
{
    prim();
    kruskal();
    return 0;
}

/*
OUTPUT
------
Prim:
  0 - 1  cost 2
  1 - 2  cost 3
  1 - 4  cost 5
  0 - 3  cost 6
  Total = 16
Kruskal:
  0 - 1  cost 2
  1 - 2  cost 3
  1 - 4  cost 5
  0 - 3  cost 6
  Total = 16
*/
