/*
 * Program : Hamiltonian cycle (backtracking)
 * Idea    : Visit each vertex exactly once and return to the start.
 * Time    : O(V!) worst
 */

#include <stdio.h>
#define V 5

int graph[V][V] = {
    {0, 1, 0, 1, 0},
    {1, 0, 1, 1, 1},
    {0, 1, 0, 0, 1},
    {1, 1, 0, 0, 1},
    {0, 1, 1, 1, 0}
};
int path[V] = {0};                  // start from vertex 0
int visited[V] = {1};

int solve(int pos)
{
    if (pos == V)                   // all visited: is there an edge back home?
        return graph[path[V - 1]][path[0]];

    for (int v = 1; v < V; v++)
        if (!visited[v] && graph[path[pos - 1]][v])
        {
            path[pos] = v;
            visited[v] = 1;
            if (solve(pos + 1))
                return 1;
            visited[v] = 0;         // undo (backtrack)
        }
    return 0;
}

int main()
{
    if (!solve(1))
    {
        printf("No Hamiltonian cycle\n");
        return 0;
    }
    printf("Hamiltonian cycle: ");
    for (int i = 0; i < V; i++)
        printf("%d -> ", path[i]);
    printf("%d\n", path[0]);
    return 0;
}

/*
OUTPUT
------
Hamiltonian cycle: 0 -> 1 -> 2 -> 4 -> 3 -> 0
*/
