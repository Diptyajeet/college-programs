"""
Program : Graph traversal: BFS and DFS
Idea    : BFS uses a queue and goes level by level. DFS goes deep first using recursion.
Time    : O(V^2) with a matrix
"""

from collections import deque       # a fast queue

# Adjacency list: vertex -> its neighbours.
# With a list the time is O(V + E), faster than a matrix.
graph = {
    0: [1, 2], 1: [0, 3, 4], 2: [0, 4],
    3: [1, 5], 4: [1, 2, 5], 5: [3, 4],
}


def bfs(start):
    visited = {start}
    queue = deque([start])
    while queue:
        u = queue.popleft()
        print(u, end=" ")
        for v in graph[u]:
            if v not in visited:
                visited.add(v)      # mark now, so it is not added twice
                queue.append(v)


def dfs(u, visited):
    visited.add(u)
    print(u, end=" ")
    for v in graph[u]:
        if v not in visited:
            dfs(v, visited)


print("BFS from 0:", end=" ")
bfs(0)
print("\nDFS from 0:", end=" ")
dfs(0, set())
print()

"""
OUTPUT
------
BFS from 0: 0 1 2 3 4 5
DFS from 0: 0 1 3 5 4 2
"""
