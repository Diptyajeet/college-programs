"""
Program : Rotate an array to the right by k
Idea    : Reverse all, then reverse the first k, then reverse the rest.
Time    : O(n), extra space O(1)
"""

def reverse(a, low, high):
    while low < high:
        a[low], a[high] = a[high], a[low]
        low += 1
        high -= 1


def rotate_right(a, k):
    n = len(a)
    if n == 0:
        return
    k = k % n                       # n turns give the same array again
    reverse(a, 0, n - 1)            # 7 6 5 4 3 2 1
    reverse(a, 0, k - 1)            # 5 6 7 4 3 2 1
    reverse(a, k, n - 1)            # 5 6 7 1 2 3 4


a = [1, 2, 3, 4, 5, 6, 7]
print("Array:", *a)
rotate_right(a, 3)
print("Rotated right by 3:", *a)
rotate_right(a, 11)                 # same as 4, so we get the first array back
print("Rotated right by 11:", *a)
# Short way with extra space: a[-k:] + a[:-k]

"""
OUTPUT
------
Array: 1 2 3 4 5 6 7
Rotated right by 3: 5 6 7 1 2 3 4
Rotated right by 11: 1 2 3 4 5 6 7
"""
