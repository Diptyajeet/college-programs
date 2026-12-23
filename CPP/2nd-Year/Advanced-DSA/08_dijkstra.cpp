/*
 * Program : Dijkstra shortest path
 * Idea    : Always pick the nearest unvisited vertex and improve its neighbours. No negative weights.
 * Time    : O(V^2)
 */

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int, int> Pair;
const int INF = 1e9;                // means "no path yet"

int main()
{
    // graph[u] = list of {neighbour, weight}
    vector<vector<Pair>> graph = {
        {{1, 10}, {3, 5}},
        {{2, 1}, {3, 2}},
        {{4, 4}},
        {{1, 3}, {2, 9}, {4, 2}},
        {{0, 7}, {2, 6}}
    };
    int source = 0;
    vector<int> dist(graph.size(), INF);
    dist[source] = 0;

    // Min-heap of {distance, vertex}: the nearest vertex is always on top.
    // This makes it O((V + E) log V).
    priority_queue<Pair, vector<Pair>, greater<Pair>> heap;
    heap.push({0, source});

    while (!heap.empty())
    {
        int d = heap.top().first, u = heap.top().second;
        heap.pop();
        if (d > dist[u])
            continue;               // old entry, a shorter path is known
        for (Pair edge : graph[u])
        {
            int v = edge.first, w = edge.second;
            if (dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                heap.push({dist[v], v});
            }
        }
    }

    cout << "Shortest distance from vertex " << source << endl;
    for (size_t i = 0; i < dist.size(); i++)
        cout << "to " << i << " = " << dist[i] << endl;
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
