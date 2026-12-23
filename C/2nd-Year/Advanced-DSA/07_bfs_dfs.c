/*
 * Program : Graph traversal: BFS and DFS
 * Idea    : BFS uses a queue and goes level by level. DFS goes deep first using recursion.
 * Time    : O(V^2) with a matrix
 */

#include <stdio.h>
#define V 6

// 1 = there is an edge.   0-1, 0-2, 1-3, 1-4, 2-4, 3-5, 4-5
int graph[V][V] = {
    {0, 1, 1, 0, 0, 0},
    {1, 0, 0, 1, 1, 0},
    {1, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 1},
    {0, 1, 1, 0, 0, 1},
    {0, 0, 0, 1, 1, 0}
};

void bfs(int start)
{
    int visited[V] = {0}, queue[V], front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear)            // until the queue is empty
    {
        int u = queue[front++];
        printf("%d ", u);
        for (int v = 0; v < V; v++)
            if (graph[u][v] && !visited[v])
            {
                visited[v] = 1;     // mark now, so it is not added twice
                queue[rear++] = v;
            }
    }
}

void dfs(int u, int visited[])
{
    visited[u] = 1;
    printf("%d ", u);
    for (int v = 0; v < V; v++)
        if (graph[u][v] && !visited[v])
            dfs(v, visited);
}

int main()
{
    int visited[V] = {0};
    printf("BFS from 0: ");
    bfs(0);
    printf("\nDFS from 0: ");
    dfs(0, visited);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
BFS from 0: 0 1 2 3 4 5
DFS from 0: 0 1 3 5 4 2
*/
