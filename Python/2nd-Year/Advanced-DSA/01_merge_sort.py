"""
Program : Merge sort
Idea    : Divide into halves, sort each half, then merge the two sorted halves.
Time    : O(n log n) always
"""

def merge(left, right):
    """Join two sorted lists into one sorted list."""
    result = []
    i = j = 0
    while i < len(left) and j < len(right):
        if left[i] <= right[j]:         # take the smaller front value
            result.append(left[i])
            i += 1
        else:
            result.append(right[j])
            j += 1
    return result + left[i:] + right[j:]    # add what is left


def merge_sort(a):
    if len(a) <= 1:                     # one element is already sorted
        return a
    mid = len(a) // 2
    return merge(merge_sort(a[:mid]), merge_sort(a[mid:]))


a = [38, 27, 43, 3, 9, 82, 10]
print("Sorted:", *merge_sort(a))

"""
OUTPUT
------
Sorted: 3 9 10 27 38 43 82
"""
