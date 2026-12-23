"""
Program : Union-Find (disjoint sets)
Idea    : Every group has one root. Same root = same group. Join two groups by joining their roots.
Time    : almost O(1) for each operation
"""

class UnionFind:
    def __init__(self, n):
        self.parent = list(range(n))    # everybody starts alone, as its own parent
        self.size = [1] * n
        self.groups = n

    def find(self, x):
        if self.parent[x] != x:
            self.parent[x] = self.find(self.parent[x])  # path compression
        return self.parent[x]

    def unite(self, a, b):
        """Returns False if they were already together."""
        a, b = self.find(a), self.find(b)
        if a == b:
            return False
        if self.size[a] < self.size[b]:     # put the small group under the big one
            a, b = b, a
        self.parent[b] = a
        self.size[a] += self.size[b]
        self.groups -= 1
        return True


u = UnionFind(6)
for a, b in [(0, 1), (1, 2), (3, 4), (0, 2)]:
    print(f"Join {a} and {b}:", "joined" if u.unite(a, b) else "already together")
print("Groups =", u.groups)
print("0 and 2 together?", "Yes" if u.find(0) == u.find(2) else "No")
print("0 and 4 together?", "Yes" if u.find(0) == u.find(4) else "No")

"""
OUTPUT
------
Join 0 and 1: joined
Join 1 and 2: joined
Join 3 and 4: joined
Join 0 and 2: already together
Groups = 3
0 and 2 together? Yes
0 and 4 together? No
"""
