"""
Program : Stack using an array
Idea    : LIFO: Last In, First Out. Like a pile of plates.
Time    : push, pop, peek O(1)
"""

class Stack:
    def __init__(self, size):       # constructor: runs at creation
        self.items = []
        self.size = size

    def push(self, value):
        if len(self.items) == self.size:
            print(f"Push {value}: Stack Overflow")
            return
        self.items.append(value)    # the end of the list is the top
        print("Push", value)

    def pop(self):
        if not self.items:          # an empty list counts as False
            print("Pop: Stack Underflow")
            return
        print("Pop", self.items.pop())

    def peek(self):
        return self.items[-1]       # -1 = last item


s = Stack(3)
s.push(10)
s.push(20)
s.push(30)
s.push(40)                          # no space left
print("Top element =", s.peek())
s.pop()
s.pop()
s.pop()
s.pop()                             # nothing left

"""
OUTPUT
------
Push 10
Push 20
Push 30
Push 40: Stack Overflow
Top element = 30
Pop 30
Pop 20
Pop 10
Pop: Stack Underflow
"""
