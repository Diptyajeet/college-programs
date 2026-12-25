"""
Program : Maximum of every window using a deque
Idea    : Keep only the numbers that can still be a maximum. They go down, so the front is the biggest.
Time    : O(n)
"""

from collections import deque


def window_maximum(a, k):
    answer = []
    if k < 1:
        return answer
    queue = deque()                         # positions, their values go down
    for i, x in enumerate(a):
        if queue and queue[0] <= i - k:
            queue.popleft()                 # this one left the window
        while queue and a[queue[-1]] <= x:
            queue.pop()                     # smaller and older: never useful again
        queue.append(i)
        if i >= k - 1:
            answer.append(a[queue[0]])      # the front is the biggest
    return answer


a = [1, 3, -1, -3, 5, 3, 6, 7]
print("Array:", *a)
print("Maximum of every 3:", *window_maximum(a, 3))

"""
OUTPUT
------
Array: 1 3 -1 -3 5 3 6 7
Maximum of every 3: 3 3 5 5 6 7
"""
