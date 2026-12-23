"""
Program : Hamiltonian cycle (backtracking)
Idea    : Visit each vertex exactly once and return to the start.
Time    : O(V!) worst
"""

graph = {
    0: [1, 3], 1: [0, 2, 3, 4], 2: [1, 4],
    3: [0, 1, 4], 4: [1, 2, 3],
}
path = [0]                          # start from vertex 0


def solve():
    if len(path) == len(graph):     # all visited: is there an edge back home?
        return path[0] in graph[path[-1]]

    for v in graph[path[-1]]:
        if v not in path:
            path.append(v)
            if solve():
                return True
            path.pop()              # undo (backtrack)
    return False


if solve():
    print("Hamiltonian cycle:", " -> ".join(map(str, path + [path[0]])))
else:
    print("No Hamiltonian cycle")

"""
OUTPUT
------
Hamiltonian cycle: 0 -> 1 -> 2 -> 4 -> 3 -> 0
"""
