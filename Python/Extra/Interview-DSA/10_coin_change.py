"""
Program : Coin change: fewest coins (DP)
Idea    : Best for an amount = 1 + best for (amount - coin). Try every coin.
Time    : O(amount x coins)
"""

coins = [1, 5, 6]
amount = 11
INF = float("inf")                  # means "not possible"

best = [0] + [INF] * amount         # amount 0 needs 0 coins
last = [0] * (amount + 1)           # coin used at the end

for x in range(1, amount + 1):
    for coin in coins:
        if coin <= x and best[x - coin] + 1 < best[x]:
            best[x] = best[x - coin] + 1
            last[x] = coin

print("Coins: 1 5 6, Amount:", amount)
if best[amount] == INF:
    print("Not possible")
else:
    print("Fewest coins =", best[amount])
    used = []
    x = amount
    while x > 0:                    # walk back to 0
        used.append(last[x])
        x -= last[x]
    print("Used:", *used)

"""
OUTPUT
------
Coins: 1 5 6, Amount: 11
Fewest coins = 2
Used: 5 6
"""
