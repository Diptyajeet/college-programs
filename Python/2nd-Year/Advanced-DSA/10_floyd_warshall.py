"""
Program : Floyd-Warshall all-pairs shortest path
Idea    : For every pair (i, j), check if going through k is shorter.
Time    : O(V^3)
"""

INF = float("inf")
d = [
    [0, 3, INF, 7],
    [8, 0, 2, INF],
    [5, INF, 0, 1],
    [2, INF, INF, 0],
]
V = len(d)

# k must be the OUTER loop: it is the vertex we pass through
for k in range(V):
    for i in range(V):
        for j in range(V):
            d[i][j] = min(d[i][j], d[i][k] + d[k][j])

print("Shortest distance between all pairs")
for row in d:
    for x in row:
        print(f"{x:4}", end="")
    print()

"""
OUTPUT
------
Shortest distance between all pairs
   0   3   5   6
   5   0   2   3
   3   6   0   1
   2   5   7   0
"""
