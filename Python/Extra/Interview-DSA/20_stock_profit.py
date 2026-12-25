"""
Program : Best time to buy and sell a stock
Idea    : Remember the lowest price so far. For every day, check the profit if we sell on that day.
Time    : O(n)
"""

def max_profit(price):
    if not price:
        return 0
    lowest, best = price[0], 0
    for today in price:
        best = max(best, today - lowest)    # sell today
        lowest = min(lowest, today)         # a better day to buy
    return best


for price in ([7, 1, 5, 3, 6, 4], [9, 7, 4, 1]):        # the second is always falling, so do not buy
    print("Prices", *price, end=": ")
    print("profit =", max_profit(price))

"""
OUTPUT
------
Prices 7 1 5 3 6 4: profit = 5
Prices 9 7 4 1: profit = 0
"""
