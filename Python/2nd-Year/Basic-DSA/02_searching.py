"""
Program : Linear search and binary search
Idea    : Linear checks one by one. Binary needs a SORTED array and removes half each time.
Time    : linear O(n), binary O(log n)
"""

# Both functions return the index, or -1 if the key is not found

def linear_search(a, key):
    for i in range(len(a)):
        if a[i] == key:
            return i
    return -1


def binary_search(a, key):
    low, high = 0, len(a) - 1
    while low <= high:
        mid = (low + high) // 2
        if a[mid] == key:
            return mid
        if a[mid] < key:
            low = mid + 1           # key is in the right half
        else:
            high = mid - 1          # key is in the left half
    return -1


a = [2, 5, 8, 12, 16, 23, 38, 56]   # already sorted
print("Array:", *a)
key = int(input("Enter number to search: "))

print("Linear search: index", linear_search(a, key))
print("Binary search: index", binary_search(a, key))
print("(-1 means not found)")

"""
OUTPUT
------
Array: 2 5 8 12 16 23 38 56
Enter number to search: 23
Linear search: index 5
Binary search: index 5
(-1 means not found)
"""
