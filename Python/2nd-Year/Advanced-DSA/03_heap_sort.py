"""
Program : Heap sort
Idea    : Build a max heap (parent bigger than children), then move the root to the end again and again.
Time    : O(n log n)
"""

def heapify(a, n, i):
    """Push a[i] down until it is bigger than its children."""
    largest = i
    left, right = 2 * i + 1, 2 * i + 2      # children in the list

    if left < n and a[left] > a[largest]:
        largest = left
    if right < n and a[right] > a[largest]:
        largest = right

    if largest != i:
        a[i], a[largest] = a[largest], a[i]
        heapify(a, n, largest)


def heap_sort(a):
    n = len(a)
    for i in range(n // 2 - 1, -1, -1):     # build the max heap
        heapify(a, n, i)
    for end in range(n - 1, 0, -1):
        a[0], a[end] = a[end], a[0]         # biggest value goes to the end
        heapify(a, end, 0)                  # fix the smaller heap


a = [12, 11, 13, 5, 6, 7]
heap_sort(a)
print("Sorted:", *a)

"""
OUTPUT
------
Sorted: 5 6 7 11 12 13
"""
