"""
Program : Bellman-Ford shortest path
Idea    : Relax every edge V-1 times. Works with negative weights and finds negative cycles.
Time    : O(V x E)
"""

# (from, to, weight)
edges = [
    (0, 1, -1), (0, 2, 4), (1, 2, 3), (1, 3, 2),
    (1, 4, 2), (3, 2, 5), (3, 1, 1), (4, 3, -3),
]
V = 5
INF = float("inf")


def bellman_ford(source):
    dist = [INF] * V
    dist[source] = 0
    for _ in range(V - 1):
        for u, v, w in edges:
            if dist[u] + w < dist[v]:
                dist[v] = dist[u] + w

    # One extra check: still improving means a negative cycle
    for u, v, w in edges:
        if dist[u] + w < dist[v]:
            return None
    return dist


dist = bellman_ford(0)
if dist is None:
    print("Negative cycle found")
else:
    print("Shortest distance from vertex 0")
    for v in range(V):
        print("to", v, "=", dist[v])

"""
OUTPUT
------
Shortest distance from vertex 0
to 0 = 0
to 1 = -1
to 2 = 2
to 3 = -2
to 4 = 1
"""
