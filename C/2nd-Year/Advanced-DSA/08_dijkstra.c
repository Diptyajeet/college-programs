/*
 * Program : Dijkstra shortest path
 * Idea    : Always pick the nearest unvisited vertex and improve its neighbours. No negative weights.
 * Time    : O(V^2)
 */

#include <stdio.h>
#define V 5
#define INF 9999                    // means "no path yet"

int main()
{
    int graph[V][V] = {             // 0 = no edge, others = weight
        {0, 10, 0, 5, 0},
        {0, 0, 1, 2, 0},
        {0, 0, 0, 0, 4},
        {0, 3, 9, 0, 2},
        {7, 0, 6, 0, 0}
    };
    int dist[V], done[V] = {0}, source = 0;

    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[source] = 0;

    for (int round = 0; round < V; round++)
    {
        int u = -1;                 // nearest vertex that is not done
        for (int i = 0; i < V; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        if (dist[u] == INF)
            break;                  // the rest cannot be reached
        done[u] = 1;

        for (int v = 0; v < V; v++) // is the path through u shorter?
            if (graph[u][v] && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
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
to 1 = 8
to 2 = 9
to 3 = 5
to 4 = 7
*/
