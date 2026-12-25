"""
Program : Majority element (Boyer-Moore voting)
Idea    : Same number: +1 vote, other number: -1. A number that appears more than n/2 times always wins.
Time    : O(n), extra space O(1)
"""

def majority(a):
    candidate, votes = None, 0
    for x in a:
        if votes == 0:
            candidate = x                   # start again with a new candidate
        votes += 1 if x == candidate else -1

    # the candidate can be wrong, so count it
    return candidate if a.count(candidate) > len(a) // 2 else None


for a in ([2, 7, 2, 2, 5, 2, 7], [1, 2, 3, 1]):
    x = majority(a)
    print(*a, end=": ")
    print("no majority" if x is None else f"majority is {x}")

"""
OUTPUT
------
2 7 2 2 5 2 7: majority is 2
1 2 3 1: no majority
"""
