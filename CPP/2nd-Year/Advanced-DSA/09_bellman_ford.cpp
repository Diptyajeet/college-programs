/*
 * Program : Bellman-Ford shortest path
 * Idea    : Relax every edge V-1 times. Works with negative weights and finds negative cycles.
 * Time    : O(V x E)
 */

#include <iostream>
#include <vector>
using namespace std;

struct Edge
{
    int from, to, weight;
};

int main()
{
    const int V = 5, INF = 1e9;
    vector<Edge> edges = {
        {0, 1, -1}, {0, 2, 4}, {1, 2, 3}, {1, 3, 2},
        {1, 4, 2}, {3, 2, 5}, {3, 1, 1}, {4, 3, -3}
    };
    vector<int> dist(V, INF);
    int source = 0;
    dist[source] = 0;

    // One extra round (round V) is only to check for a negative cycle
    for (int round = 1; round <= V; round++)
        for (Edge e : edges)
            if (dist[e.from] != INF && dist[e.from] + e.weight < dist[e.to])
            {
                if (round == V)     // still improving? then it never ends
                {
                    cout << "Negative cycle found" << endl;
                    return 0;
                }
                dist[e.to] = dist[e.from] + e.weight;
            }

    cout << "Shortest distance from vertex " << source << endl;
    for (int i = 0; i < V; i++)
        cout << "to " << i << " = " << dist[i] << endl;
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
