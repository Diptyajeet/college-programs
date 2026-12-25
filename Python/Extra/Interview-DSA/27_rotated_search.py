"""
Program : Binary search in a rotated sorted array
Idea    : One half is always sorted. Check if the key is inside that half, else go to the other half.
Time    : O(log n)
"""

def search_rotated(a, key):
    low, high = 0, len(a) - 1
    while low <= high:
        mid = (low + high) // 2
        if a[mid] == key:
            return mid
        if a[low] <= a[mid]:                # the left half is sorted
            if a[low] <= key < a[mid]:
                high = mid - 1              # the key is inside it
            else:
                low = mid + 1
        else:                               # the right half is sorted
            if a[mid] < key <= a[high]:
                low = mid + 1
            else:
                high = mid - 1
    return -1


a = [40, 50, 60, 70, 10, 20, 30]            # sorted, then rotated
print("Array:", *a)
for key in (20, 40, 35):
    print(key, "is at position", search_rotated(a, key))

"""
OUTPUT
------
Array: 40 50 60 70 10 20 30
20 is at position 5
40 is at position 0
35 is at position -1
"""
