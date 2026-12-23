"""
Program : Slicing and comprehensions
Idea    : Build a new list, set or dictionary in one readable line.
Time    : O(n)
"""

# Slicing: [start : stop : step], stop is not included
a = [0, 1, 2, 3, 4, 5, 6]
print("a[1:4] =", a[1:4])
print("a[:3] =", a[:3], " a[-2:] =", a[-2:])
print("a[::-1] =", a[::-1])

# The long way
squares = []
for x in a:
    squares.append(x * x)
print("Loop:", squares)

# The same in one line: [result for item in list]
print("Comprehension:", [x * x for x in a])

# With a condition: [result for item in list if condition]
print("Even squares:", [x * x for x in a if x % 2 == 0])

# Dictionary comprehension
words = ["cat", "horse", "bee"]
print("Lengths:", {w: len(w) for w in words})

# Two loops: turn a 2D list into a 1D list
matrix = [[1, 2], [3, 4]]
print("Flat:", [x for row in matrix for x in row])

"""
OUTPUT
------
a[1:4] = [1, 2, 3]
a[:3] = [0, 1, 2]  a[-2:] = [5, 6]
a[::-1] = [6, 5, 4, 3, 2, 1, 0]
Loop: [0, 1, 4, 9, 16, 25, 36]
Comprehension: [0, 1, 4, 9, 16, 25, 36]
Even squares: [0, 4, 16, 36]
Lengths: {'cat': 3, 'horse': 5, 'bee': 3}
Flat: [1, 2, 3, 4]
"""
