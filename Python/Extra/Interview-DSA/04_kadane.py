"""
Program : Maximum subarray sum (Kadane)
Idea    : At each number: continue the old sum, or start fresh from here? Take the bigger one.
Time    : O(n)
"""

a = [-2, 1, -3, 4, -1, 2, 1, -5, 4]
current = best = a[0]
start = best_start = best_end = 0

for i in range(1, len(a)):
    if current < 0:                 # a negative sum only hurts: start fresh
        current = a[i]
        start = i
    else:
        current += a[i]

    if current > best:
        best = current
        best_start, best_end = start, i

print("Maximum sum =", best)
print("Subarray:", *a[best_start:best_end + 1])

"""
OUTPUT
------
Maximum sum = 6
Subarray: 4 -1 2 1
"""
