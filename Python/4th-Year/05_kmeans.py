"""
Program : ML: K-means clustering
Idea    : Put each point in the nearest group, move the center to the group average, repeat.
Time    : O(n x k x rounds)
"""

data = [2, 4, 6, 20, 24, 28]
centers = [2, 4]                    # first guess

for round_no in range(1, 11):
    groups = [[], []]
    for x in data:                  # 1) join the nearest center
        k = 0 if abs(x - centers[0]) <= abs(x - centers[1]) else 1
        groups[k].append(x)

    # 2) move each center to the average of its group
    new = [sum(g) / len(g) if g else c for g, c in zip(groups, centers)]
    print(f"Round {round_no}: centers = {new[0]:.2f}, {new[1]:.2f}")
    if new == centers:
        break                       # centers stopped moving
    centers = new

for i, g in enumerate(groups, start=1):
    print(f"Group {i}:", *g)

"""
OUTPUT
------
Round 1: centers = 2.00, 16.40
Round 2: centers = 4.00, 24.00
Round 3: centers = 4.00, 24.00
Group 1: 2 4 6
Group 2: 20 24 28
"""
