"""
Program : Prefix sum: fast range sum
Idea    : Store running totals once. Then sum of l..r = prefix[r+1] - prefix[l].
Time    : build O(n), each query O(1)
"""

a = [3, 1, 4, 1, 5, 9]
prefix = [0]                        # prefix[i] = sum of the first i numbers
for x in a:
    prefix.append(prefix[-1] + x)

print("Array:", *a)
for l, r in [(0, 2), (1, 4), (0, 5)]:
    print(f"Sum of index {l} to {r} =", prefix[r + 1] - prefix[l])

"""
OUTPUT
------
Array: 3 1 4 1 5 9
Sum of index 0 to 2 = 8
Sum of index 1 to 4 = 11
Sum of index 0 to 5 = 23
"""
