"""
Program : Knapsack: fractional (greedy) and 0/1 (DP)
Idea    : Fractional takes the best value per kg first. 0/1 must decide take or skip for each item.
Time    : greedy O(n log n), DP O(n x W)
"""

def fractional(items, space):
    """Greedy: best value per kg first."""
    total = 0
    for value, weight in sorted(items, key=lambda it: it[0] / it[1], reverse=True):
        take = min(weight, space)
        total += value / weight * take      # a part is allowed
        space -= take
    return total


def zero_one(items, capacity):
    """best[i][w] = best value using the first i items and capacity w"""
    n = len(items)
    best = [[0] * (capacity + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        value, weight = items[i - 1]
        for w in range(1, capacity + 1):
            best[i][w] = best[i - 1][w]     # skip the item
            if weight <= w:                 # or take it
                best[i][w] = max(best[i][w], value + best[i - 1][w - weight])
    return best[n][capacity]


items = [(60, 10), (100, 20), (120, 30)]    # (value, weight)
capacity = 50
print("Capacity =", capacity)
print(f"Fractional knapsack = {fractional(items, capacity):.2f}")
print("0/1 knapsack =", zero_one(items, capacity))

"""
OUTPUT
------
Capacity = 50
Fractional knapsack = 240.00
0/1 knapsack = 220
"""
