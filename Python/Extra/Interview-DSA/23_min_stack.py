"""
Program : Stack that also gives the minimum
Idea    : With every number, also save the smallest number at that moment.
Time    : O(1) for every operation
"""

class MinStack:
    def __init__(self):
        self.items = []                 # pairs: (number, smallest number up to here)

    def push(self, x):
        smallest = min(x, self.items[-1][1]) if self.items else x
        self.items.append((x, smallest))

    def pop(self):
        if not self.items:
            return False
        self.items.pop()                # the old minimum comes back by itself
        return True

    # Use these two only when the stack is not empty
    def top(self):
        return self.items[-1][0]

    def get_min(self):
        return self.items[-1][1]


s = MinStack()
for x in (5, 3, 8, 2):
    s.push(x)
    print(f"Push {x}: minimum =", s.get_min())
for _ in range(3):
    s.pop()
    print(f"Pop: top = {s.top()}, minimum = {s.get_min()}")

"""
OUTPUT
------
Push 5: minimum = 5
Push 3: minimum = 3
Push 8: minimum = 3
Push 2: minimum = 2
Pop: top = 8, minimum = 3
Pop: top = 3, minimum = 3
Pop: top = 5, minimum = 5
"""
