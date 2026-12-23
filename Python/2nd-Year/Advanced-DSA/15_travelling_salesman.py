"""
Program : Travelling salesman problem
Idea    : Visit every city once and return home. A bit mask remembers which cities are visited.
Time    : O(n^2 x 2^n)
"""

from functools import lru_cache     # remembers answers already calculated

dist = [
    [0, 10, 15, 20],
    [10, 0, 35, 25],
    [15, 35, 0, 30],
    [20, 25, 30, 0],
]
N = len(dist)
ALL = (1 << N) - 1                  # every bit is 1


@lru_cache(None)
def tsp(visited, city):
    """visited is a bit mask: 0b0101 means cities 0 and 2 are visited.
    Returns (cost, path)."""
    if visited == ALL:
        return dist[city][0], (0,)              # go back home

    best = (float("inf"), ())
    for c in range(N):
        if visited & (1 << c):
            continue                            # already visited
        cost, path = tsp(visited | (1 << c), c)
        cost += dist[city][c]
        if cost < best[0]:
            best = (cost, (c,) + path)
    return best


cost, path = tsp(1, 0)              # start at city 0
print("Minimum cost =", cost)
print("Path: 0 ->", " -> ".join(map(str, path)))

"""
OUTPUT
------
Minimum cost = 80
Path: 0 -> 1 -> 3 -> 2 -> 0
"""
