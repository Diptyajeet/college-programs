"""
Program : Dijkstra shortest path
Idea    : Always pick the nearest unvisited vertex and improve its neighbours. No negative weights.
Time    : O(V^2)
"""

import heapq                        # the smallest item always comes out first

# vertex -> {neighbour: weight}
graph = {
    0: {1: 10, 3: 5},
    1: {2: 1, 3: 2},
    2: {4: 4},
    3: {1: 3, 2: 9, 4: 2},
    4: {0: 7, 2: 6},
}
INF = float("inf")                  # infinity: means "no path yet"


def dijkstra(source):
    """With a heap the time is O((V + E) log V)."""
    dist = {v: INF for v in graph}
    dist[source] = 0
    heap = [(0, source)]            # (distance, vertex)
    while heap:
        d, u = heapq.heappop(heap)
        if d > dist[u]:
            continue                # old entry, a shorter path is known
        for v, w in graph[u].items():
            if d + w < dist[v]:
                dist[v] = d + w
                heapq.heappush(heap, (dist[v], v))
    return dist


print("Shortest distance from vertex 0")
for v, d in dijkstra(0).items():
    print("to", v, "=", d)

"""
OUTPUT
------
Shortest distance from vertex 0
to 0 = 0
to 1 = 8
to 2 = 9
to 3 = 5
to 4 = 7
"""
