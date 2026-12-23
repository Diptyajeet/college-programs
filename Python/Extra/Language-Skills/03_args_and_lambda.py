"""
Program : *args, **kwargs and lambda
Idea    : Functions can take any number of values. A lambda is a small function in one line.
"""

def add_all(*args):                 # args is a tuple of all values
    return sum(args)


def show_info(**kwargs):            # kwargs is a dictionary of name=value
    for key, value in kwargs.items():
        print("  ", key, "=", value)


print("add_all(1, 2) =", add_all(1, 2))
print("add_all(1, 2, 3, 4) =", add_all(1, 2, 3, 4))
print("show_info:")
show_info(name="Priya", marks=91)

# * opens a list into separate values
numbers = [5, 6, 7]
print("add_all(*numbers) =", add_all(*numbers))

# lambda parameters: result
square = lambda x: x * x            # only to show the idea, def is better here
print("square(6) =", square(6))

# Best use of lambda: tell sort HOW to compare
students = [("Amit", 78), ("Priya", 91), ("Rahul", 66)]
print("By marks:", sorted(students, key=lambda s: s[1], reverse=True))

print("map:", list(map(lambda x: x + 1, numbers)))
print("filter:", list(filter(lambda x: x > 5, numbers)))

"""
OUTPUT
------
add_all(1, 2) = 3
add_all(1, 2, 3, 4) = 10
show_info:
   name = Priya
   marks = 91
add_all(*numbers) = 18
square(6) = 36
By marks: [('Priya', 91), ('Amit', 78), ('Rahul', 66)]
map: [6, 7, 8]
filter: [6, 7]
"""
