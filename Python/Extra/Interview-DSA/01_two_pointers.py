"""
Program : Two pointers: pair with a given sum
Idea    : In a SORTED array, start from both ends. Sum too small: move left. Too big: move right.
Time    : O(n)
"""

a = [1, 3, 4, 6, 8, 11]             # must be sorted
target = 10
left, right = 0, len(a) - 1

print("Target =", target)
while left < right:
    total = a[left] + a[right]
    if total == target:
        print("Pair found:", a[left], "+", a[right])
        break
    if total < target:
        left += 1                   # need a bigger sum
    else:
        right -= 1                  # need a smaller sum
else:                               # runs only if there was no break
    print("No pair found")

"""
OUTPUT
------
Target = 10
Pair found: 4 + 6
"""
