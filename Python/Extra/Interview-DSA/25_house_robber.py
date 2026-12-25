"""
Program : House robber: biggest sum without neighbours (DP)
Idea    : For every house: rob it and add the best from 2 houses before, or skip it.
Time    : O(n), extra space O(1)
"""

def rob(money):
    before = best = 0                   # best answer without and with the last house
    for x in money:
        # rob this house (then the last one is not allowed), or skip it
        before, best = best, max(best, before + x)
    return best


for money in ([2, 7, 9, 3, 1], [5, 1, 1, 5]):       # 2 + 9 + 1 and 5 + 5
    print("Houses", *money, end=": ")
    print("best =", rob(money))

"""
OUTPUT
------
Houses 2 7 9 3 1: best = 12
Houses 5 1 1 5: best = 10
"""
