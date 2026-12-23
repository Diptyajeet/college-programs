"""
Program : Generators and yield
Idea    : yield gives one value at a time, so a huge series needs almost no memory.
Time    : O(1) memory
"""

from itertools import islice


def countdown(n):
    while n > 0:
        yield n                     # give one value and PAUSE here
        n -= 1                      # continue from here next time


gen = countdown(3)
print("next:", next(gen))
print("next:", next(gen))
print("In a loop:", *countdown(5))


def fibonacci():
    """Endless series. It is fine, because values are made only when asked."""
    a, b = 0, 1
    while True:
        yield a
        a, b = b, a + b


print("First 8 Fibonacci:", *islice(fibonacci(), 8))

# Round brackets make a generator: no list is stored in memory
total = sum(x * x for x in range(1, 1001))
print("Sum of squares up to 1000 =", total)

"""
OUTPUT
------
next: 3
next: 2
In a loop: 5 4 3 2 1
First 8 Fibonacci: 0 1 1 2 3 5 8 13
Sum of squares up to 1000 = 333833500
"""
