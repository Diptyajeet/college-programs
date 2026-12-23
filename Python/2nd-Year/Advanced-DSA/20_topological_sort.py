"""
Program : Topological sort (Kahn)
Idea    : Take a vertex that waits for nothing, then remove its arrows. If some vertices are left, there is a cycle.
Time    : O(V + E), with a matrix O(V^2)
"""

from collections import deque


def topological_sort(graph):
    """graph[a] = all vertices that must come after a.
    The answer is shorter than the graph if there is a cycle."""
    in_degree = {v: 0 for v in graph}   # arrows coming in = things to wait for
    for a in graph:
        for b in graph[a]:
            in_degree[b] += 1

    ready = deque(v for v in graph if in_degree[v] == 0)    # these wait for nothing
    order = []
    while ready:
        a = ready.popleft()
        order.append(a)
        for b in graph[a]:
            in_degree[b] -= 1
            if in_degree[b] == 0:       # it does not wait any more
                ready.append(b)
    return order


def show(graph):
    order = topological_sort(graph)
    if len(order) < len(graph):
        print("Not possible, there is a cycle")
    else:
        print("Order:", *order)


graph = {0: [], 1: [], 2: [3], 3: [1], 4: [0, 1], 5: [0, 2]}
print("Edges: 2->3 3->1 4->0 4->1 5->0 5->2")
show(graph)
print("Add 1->2, so 1, 2 and 3 wait for each other")
graph[1].append(2)
show(graph)

"""
OUTPUT
------
Edges: 2->3 3->1 4->0 4->1 5->0 5->2
Order: 4 5 0 2 3 1
Add 1->2, so 1, 2 and 3 wait for each other
Not possible, there is a cycle
"""
