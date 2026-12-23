"""
Program : Bubble, selection and insertion sort
Idea    : Bubble swaps neighbours, selection picks the smallest, insertion places like playing cards.
Time    : O(n^2) each
"""

def bubble_sort(a):
    n = len(a)
    for i in range(n - 1):
        swapped = False
        for j in range(n - 1 - i):
            if a[j] > a[j + 1]:
                a[j], a[j + 1] = a[j + 1], a[j]
                swapped = True
        if not swapped:             # no swap means already sorted
            break
    return a


def selection_sort(a):
    n = len(a)
    for i in range(n - 1):
        smallest = i
        for j in range(i + 1, n):
            if a[j] < a[smallest]:
                smallest = j
        a[i], a[smallest] = a[smallest], a[i]   # smallest goes in front
    return a


def insertion_sort(a):
    for i in range(1, len(a)):
        key = a[i]
        j = i - 1
        while j >= 0 and a[j] > key:
            a[j + 1] = a[j]         # shift bigger values right
            j -= 1
        a[j + 1] = key
    return a


a = [64, 25, 12, 22, 11, 90]
print("Original: ", *a)
print("Bubble:   ", *bubble_sort(a.copy()))     # copy keeps the original safe
print("Selection:", *selection_sort(a.copy()))
print("Insertion:", *insertion_sort(a.copy()))

"""
OUTPUT
------
Original:  64 25 12 22 11 90
Bubble:    11 12 22 25 64 90
Selection: 11 12 22 25 64 90
Insertion: 11 12 22 25 64 90
"""
