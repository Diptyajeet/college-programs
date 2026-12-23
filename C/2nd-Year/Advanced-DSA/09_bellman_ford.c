/*
 * Program : Bellman-Ford shortest path
 * Idea    : Relax every edge V-1 times. Works with negative weights and finds negative cycles.
 * Time    : O(V x E)
 */

#include <stdio.h>
#define V 5
#define E 8
#define INF 9999

struct Edge
{
    int from, to, weight;
};

int main()
{
    struct Edge edge[E] = {
        {0, 1, -1}, {0, 2, 4}, {1, 2, 3}, {1, 3, 2},
        {1, 4, 2}, {3, 2, 5}, {3, 1, 1}, {4, 3, -3}
    };
    int dist[V], source = 0;
    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[source] = 0;

    // One extra round (round V) is only to check for a negative cycle
    for (int round = 1; round <= V; round++)
        for (int i = 0; i < E; i++)
        {
            int u = edge[i].from, v = edge[i].to, w = edge[i].weight;
            if (dist[u] != INF && dist[u] + w < dist[v])
            {
                if (round == V)     // still improving? then it never ends
                {
                    printf("Negative cycle found\n");
                    return 0;
                }
                dist[v] = dist[u] + w;
            }
        }

    printf("Shortest distance from vertex %d\n", source);
    for (int i = 0; i < V; i++)
        printf("to %d = %d\n", i, dist[i]);
    return 0;
}

/*
OUTPUT
------
Shortest distance from vertex 0
to 0 = 0
to 1 = -1
to 2 = 2
to 3 = -2
to 4 = 1
*/
