"""
Program : Minimum and maximum by divide and conquer
Idea    : Find min and max of each half, then compare only those answers.
Time    : O(n), about 3n/2 comparisons
"""

def min_max(a, low, high):
    """Returns two values: (minimum, maximum)"""
    if low == high:                 # one element: it is both min and max
        return a[low], a[low]
    if high == low + 1:             # two elements: one comparison
        if a[low] < a[high]:
            return a[low], a[high]
        return a[high], a[low]

    mid = (low + high) // 2
    left_min, left_max = min_max(a, low, mid)
    right_min, right_max = min_max(a, mid + 1, high)
    return min(left_min, right_min), max(left_max, right_max)


a = [70, 250, 50, 80, 140, 12, 14]
smallest, largest = min_max(a, 0, len(a) - 1)
print("Minimum =", smallest)
print("Maximum =", largest)

"""
OUTPUT
------
Minimum = 12
Maximum = 250
"""
