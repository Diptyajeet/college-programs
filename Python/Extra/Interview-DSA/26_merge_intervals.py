"""
Program : Merge overlapping intervals
Idea    : Sort by start. If the next one starts before the last one ends, join them.
Time    : O(n log n)
"""

def merge_intervals(intervals):
    result = []
    for start, end in sorted(intervals):            # sort by start
        if result and start <= result[-1][1]:
            result[-1][1] = max(result[-1][1], end)     # overlap: make the last one longer
        else:
            result.append([start, end])             # gap: start a new one
    return result


def show(name, intervals):
    print(name + ":", *(f"[{start},{end}]" for start, end in intervals))


a = [[8, 10], [1, 3], [2, 6], [15, 18], [17, 20], [4, 5]]
show("Intervals", a)
show("Merged", merge_intervals(a))

"""
OUTPUT
------
Intervals: [8,10] [1,3] [2,6] [15,18] [17,20] [4,5]
Merged: [1,6] [8,10] [15,20]
"""
