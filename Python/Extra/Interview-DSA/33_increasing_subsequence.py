"""
Program : Longest increasing subsequence using binary search
Idea    : For every length, keep the smallest last number. Binary search finds where a new number goes.
Time    : O(n log n)
"""

from bisect import bisect_left


def longest_increasing(a):
    tail = []                           # tail[i] = smallest end of a sequence of length i + 1
    for x in a:
        # tail is sorted, so binary search finds the first end that is not smaller than x
        i = bisect_left(tail, x)
        if i == len(tail):
            tail.append(x)              # it goes after all the ends: longer sequence
        else:
            tail[i] = x                 # a smaller end is easier to continue
    return len(tail)


for a in ([10, 9, 2, 5, 3, 7, 101, 18], [4, 4, 4]):     # 2 3 7 18, and equal is not increasing
    print(*a, end=": ")
    print("length =", longest_increasing(a))

"""
OUTPUT
------
10 9 2 5 3 7 101 18: length = 4
4 4 4: length = 1
"""
