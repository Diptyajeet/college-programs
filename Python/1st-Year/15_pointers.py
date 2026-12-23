"""
Program : Pointers and passing values to functions
Idea    : See what happens to the original variable when a function changes its copy, and when it changes the original.
Time    : O(1)
"""

# Python has no pointers. Every variable is a NAME for an object.
# Two names can point to the same object, which works like a pointer.

a = [1, 2, 3]
b = a                       # same list, second name
c = a.copy()                # a new, separate list
b.append(4)
print("a =", a, " (changed through b)")
print("c =", c, " (separate copy)")
print("a is b:", a is b, ", a is c:", a is c)


def change_number(x):
    x = 100                 # x becomes a new name, the original is safe


def change_list(items):
    items.append(100)       # changes the original list itself


number = 5
change_number(number)
print("After change_number:", number, "(not changed)")

numbers = [5]
change_list(numbers)
print("After change_list:", numbers, "(changed)")

# Swapping needs no pointer and no temp variable
x, y = 1, 6
x, y = y, x
print("After swap: x =", x, ", y =", y)

"""
OUTPUT
------
a = [1, 2, 3, 4]  (changed through b)
c = [1, 2, 3]  (separate copy)
a is b: True , a is c: False
After change_number: 5 (not changed)
After change_list: [5, 100] (changed)
After swap: x = 6 , y = 1
"""
