"""
Program : K-th largest element using a heap
Idea    : Keep the k largest numbers in a min heap. The top is the answer.
Time    : O(n log k)
"""

import heapq


# k must be from 1 to n
def kth_largest(a, k):
    heap = []                               # min heap with the k largest numbers
    for x in a:
        heapq.heappush(heap, x)
        if len(heap) > k:
            heapq.heappop(heap)             # remove the smallest
    return heap[0]


a = [3, 2, 1, 5, 6, 4, 5]
print("Array:", *a)
for k in range(1, 5):                       # the two 5s count as two numbers
    print(f"Largest number {k} =", kth_largest(a, k))
# Ready-made: heapq.nlargest(k, a)

"""
OUTPUT
------
Array: 3 2 1 5 6 4 5
Largest number 1 = 6
Largest number 2 = 5
Largest number 3 = 5
Largest number 4 = 4
"""
