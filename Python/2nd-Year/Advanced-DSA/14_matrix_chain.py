"""
Program : Matrix chain multiplication
Idea    : Try every place to split the chain and keep the cheapest (dynamic programming).
Time    : O(n^3)
"""

# A1 = 40x20, A2 = 20x30, A3 = 30x10, A4 = 10x30
p = [40, 20, 30, 10, 30]
N = len(p) - 1                              # number of matrices
cost = [[0] * (N + 1) for _ in range(N + 1)]
split = [[0] * (N + 1) for _ in range(N + 1)]   # where the best cut is

for length in range(2, N + 1):              # short chains first
    for i in range(1, N - length + 2):
        j = i + length - 1
        cost[i][j] = float("inf")
        for k in range(i, j):               # try every cut
            c = cost[i][k] + cost[k + 1][j] + p[i - 1] * p[k] * p[j]
            if c < cost[i][j]:
                cost[i][j] = c
                split[i][j] = k


def order(i, j):
    if i == j:
        return f"A{i}"
    k = split[i][j]
    return "(" + order(i, k) + order(k + 1, j) + ")"


print("Minimum multiplications =", cost[1][N])
print("Best order =", order(1, N))

"""
OUTPUT
------
Minimum multiplications = 26000
Best order = ((A1(A2A3))A4)
"""
