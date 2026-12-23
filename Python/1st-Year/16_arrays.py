"""
Program : Arrays: sum, largest, search and bubble sort
Idea    : Visit every element with a loop. Bubble sort swaps neighbours that are in the wrong order.
Time    : search O(n), sort O(n^2)
"""

a = [42, 7, 19, 88, 3]              # a Python list works like an array
n = len(a)

# Sum and largest
total = 0
largest = a[0]
for x in a:
    total += x
    if x > largest:
        largest = x
print(f"Sum = {total}, Largest = {largest}")

# Linear search
key = 19
for i in range(n):
    if a[i] == key:
        print(f"{key} found at index {i}")

# Bubble sort: after each round the biggest value reaches the end
for i in range(n - 1):
    for j in range(n - 1 - i):
        if a[j] > a[j + 1]:
            a[j], a[j + 1] = a[j + 1], a[j]

print("Sorted:", *a)                # * prints the values without brackets

"""
OUTPUT
------
Sum = 159, Largest = 88
19 found at index 2
Sorted: 3 7 19 42 88
"""
