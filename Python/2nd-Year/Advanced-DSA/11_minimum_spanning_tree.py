"""
Program : Minimum spanning tree: Prim and Kruskal
Idea    : Prim grows one tree. Kruskal takes the cheapest edge that does not make a cycle.
Time    : Prim O(V^2), Kruskal O(E log E)
"""

V = 5
# (cost, a, b): cost is first, so sorting puts the cheapest edge first
edges = [
    (2, 0, 1), (6, 0, 3), (3, 1, 2), (8, 1, 3), (5, 1, 4), (7, 2, 4), (9, 3, 4),
]


def prim():
    in_tree = {0}                   # the tree starts from vertex 0
    total = 0
    print("Prim:")
    while len(in_tree) < V:
        # edges with exactly one end inside the tree
        outgoing = [e for e in edges if (e[1] in in_tree) != (e[2] in in_tree)]
        cost, a, b = min(outgoing)
        in_tree.update([a, b])
        total += cost
        print(f"  {a} - {b}  cost {cost}")
    print("  Total =", total)


def kruskal():
    group = list(range(V))          # every vertex starts in its own group

    def find(x):
        while group[x] != x:
            x = group[x]
        return x

    total = 0
    print("Kruskal:")
    for cost, a, b in sorted(edges):
        ga, gb = find(a), find(b)
        if ga == gb:
            continue                # same group: it would make a cycle
        group[ga] = gb              # join the two groups
        total += cost
        print(f"  {a} - {b}  cost {cost}")
    print("  Total =", total)


prim()
kruskal()

"""
OUTPUT
------
Prim:
  0 - 1  cost 2
  1 - 2  cost 3
  1 - 4  cost 5
  0 - 3  cost 6
  Total = 16
Kruskal:
  0 - 1  cost 2
  1 - 2  cost 3
  1 - 4  cost 5
  0 - 3  cost 6
  Total = 16
"""
