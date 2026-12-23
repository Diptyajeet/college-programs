"""
Program : ML: K-nearest neighbours
Idea    : Look at the K closest known points and take the majority vote.
Time    : O(n log n) or O(n x k)
"""

points = [                          # (x, y, label)
    (1, 1, "A"), (2, 1, "A"), (1, 2, "A"),
    (6, 6, "B"), (7, 6, "B"), (6, 7, "B"),
]
x, y = 5, 5                         # which group is this point in?
K = 3


def distance(p):
    # squared distance is enough for comparing
    return (p[0] - x) ** 2 + (p[1] - y) ** 2


nearest = sorted(points, key=distance)[:K]      # first K after sorting
for px, py, label in nearest:
    print(f"Neighbour ({px}, {py}) is {label}")

labels = [p[2] for p in nearest]
winner = max(set(labels), key=labels.count)     # label with the most votes
print(f"Point ({x}, {y}) belongs to {winner}")

"""
OUTPUT
------
Neighbour (6, 6) is B
Neighbour (7, 6) is B
Neighbour (6, 7) is B
Point (5, 5) belongs to B
"""
