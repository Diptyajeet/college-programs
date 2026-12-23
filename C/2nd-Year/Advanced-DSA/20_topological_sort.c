/*
 * Program : Topological sort (Kahn)
 * Idea    : Take a vertex that waits for nothing, then remove its arrows. If some vertices are left, there is a cycle.
 * Time    : O(V + E), with a matrix O(V^2)
 */

#include <stdio.h>
#define V 6

// graph[a][b] = 1 means a must come before b
int graph[V][V] = {
    {0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 0},
    {0, 1, 0, 0, 0, 0},
    {1, 1, 0, 0, 0, 0},
    {1, 0, 1, 0, 0, 0}
};

// Fills order[] and returns how many vertices were placed
int topological_sort(int order[])
{
    int in_degree[V] = {0};         // arrows coming in = things to wait for
    int count = 0;

    for (int a = 0; a < V; a++)
        for (int b = 0; b < V; b++)
            in_degree[b] += graph[a][b];

    for (int v = 0; v < V; v++)     // these wait for nothing
        if (in_degree[v] == 0)
            order[count++] = v;

    // order[] is also our queue: "front" is the next vertex to finish
    for (int front = 0; front < count; front++)
        for (int b = 0; b < V; b++)
            if (graph[order[front]][b] && --in_degree[b] == 0)
                order[count++] = b; // it does not wait any more
    return count;
}

void show()
{
    int order[V];
    int count = topological_sort(order);
    if (count < V)
    {
        printf("Not possible, there is a cycle\n");
        return;
    }
    printf("Order:");
    for (int i = 0; i < V; i++)
        printf(" %d", order[i]);
    printf("\n");
}

int main()
{
    printf("Edges: 2->3 3->1 4->0 4->1 5->0 5->2\n");
    show();
    printf("Add 1->2, so 1, 2 and 3 wait for each other\n");
    graph[1][2] = 1;
    show();
    return 0;
}

/*
OUTPUT
------
Edges: 2->3 3->1 4->0 4->1 5->0 5->2
Order: 4 5 0 2 3 1
Add 1->2, so 1, 2 and 3 wait for each other
Not possible, there is a cycle
*/
