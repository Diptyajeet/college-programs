"""
Program : Graph coloring (backtracking)
Idea    : Neighbours must not share a color. Try colors one by one and undo when stuck.
Time    : O(m^V)
"""

graph = {0: [1, 2, 3], 1: [0, 2], 2: [0, 1, 3], 3: [0, 2]}     # neighbours
COLORS = 3
color = {}                          # vertex -> color


def is_safe(v, c):
    return all(color.get(n) != c for n in graph[v])


def solve(v):
    if v == len(graph):
        return True                 # everything is colored
    for c in range(1, COLORS + 1):
        if is_safe(v, c):
            color[v] = c
            if solve(v + 1):
                return True
            del color[v]            # undo and try the next color
    return False


if solve(0):
    for v in color:
        print(f"Vertex {v} -> Color {color[v]}")
else:
    print("Not possible with", COLORS, "colors")

"""
OUTPUT
------
Vertex 0 -> Color 1
Vertex 1 -> Color 2
Vertex 2 -> Color 3
Vertex 3 -> Color 2
"""
