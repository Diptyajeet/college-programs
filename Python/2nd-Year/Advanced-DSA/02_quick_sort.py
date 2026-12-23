"""
Program : Quick sort
Idea    : Put the pivot in its correct place, smaller to the left, bigger to the right. Repeat on both sides.
Time    : average O(n log n), worst O(n^2)
"""

def partition(a, low, high):
    """Puts the last element (pivot) in its correct place."""
    pivot = a[high]
    i = low                         # next place for a smaller value
    for j in range(low, high):
        if a[j] < pivot:
            a[i], a[j] = a[j], a[i]
            i += 1
    a[i], a[high] = a[high], a[i]
    return i


def quick_sort(a, low, high):
    if low >= high:
        return
    p = partition(a, low, high)
    quick_sort(a, low, p - 1)       # left of the pivot
    quick_sort(a, p + 1, high)      # right of the pivot


a = [10, 80, 30, 90, 40, 50, 70]
quick_sort(a, 0, len(a) - 1)
print("Sorted:", *a)
# Ready-made: sorted(a) or a.sort()

"""
OUTPUT
------
Sorted: 10 30 40 50 70 80 90
"""
