"""
Program : Common mistakes in Python
Idea    : Each part shows the problem and then the correct way.
"""

# 1) A default list is made only ONCE and shared by all calls
def add_bad(item, items=[]):
    items.append(item)
    return items


def add_good(item, items=None):
    if items is None:
        items = []                      # a new list for every call
    items.append(item)
    return items


add_bad(1)
print("1) Bad:", add_bad(2), " Good:", add_good(2))

# 2) = does not copy a list
a = [1, 2]
b = a.copy()                            # WRONG: b = a
b.append(3)
print("2) a =", a, " b =", b)

# 3) [[0] * 2] * 2 repeats the SAME row
bad = [[0] * 2] * 2
bad[0][0] = 9
good = [[0] * 2 for _ in range(2)]
good[0][0] = 9
print("3) Bad:", bad, " Good:", good)

# 4) Do not remove items from a list while looping over it
numbers = [1, 2, 2, 3]
numbers = [x for x in numbers if x != 2]    # make a new list instead
print("4) Without 2:", numbers)

# 5) == compares values, "is" checks if it is the same object
x, y = [1], [1]
print("5) x == y:", x == y, " x is y:", x is y)

# 6) input() always gives text
print("6)", "5" + "5", "but", int("5") + int("5"))

# 7) Decimals are not exact
print("7)", 0.1 + 0.2 == 0.3, "but", abs((0.1 + 0.2) - 0.3) < 1e-9)

"""
OUTPUT
------
1) Bad: [1, 2]  Good: [2]
2) a = [1, 2]  b = [1, 2, 3]
3) Bad: [[9, 0], [9, 0]]  Good: [[9, 0], [0, 0]]
4) Without 2: [1, 3]
5) x == y: True  x is y: False
6) 55 but 10
7) False but True
"""
