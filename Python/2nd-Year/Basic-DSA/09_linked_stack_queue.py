"""
Program : Stack and queue using linked lists
Idea    : Stack: add and remove at the front. Queue: add at the rear, remove from the front.
Time    : O(1) each
"""

class Node:
    def __init__(self, data, next_node=None):
        self.data = data
        self.next = next_node


class Stack:
    def __init__(self):
        self.top = None

    def push(self, data):
        self.top = Node(data, self.top)     # the new node becomes the top

    def pop(self):                          # call only when not empty
        data = self.top.data
        self.top = self.top.next
        return data


class Queue:
    def __init__(self):
        self.front = None
        self.rear = None

    def enqueue(self, data):
        node = Node(data)
        if self.front is None:
            self.front = node
        else:
            self.rear.next = node           # add at the rear
        self.rear = node

    def dequeue(self):                      # call only when not empty
        data = self.front.data
        self.front = self.front.next
        return data


s = Stack()
q = Queue()
for i in range(1, 4):
    s.push(i)
    q.enqueue(i)
print("Added 1, 2, 3 to both")

print("Stack (last in, first out):", end=" ")
while s.top:
    print(s.pop(), end=" ")

print("\nQueue (first in, first out):", end=" ")
while q.front:
    print(q.dequeue(), end=" ")
print()

"""
OUTPUT
------
Added 1, 2, 3 to both
Stack (last in, first out): 3 2 1
Queue (first in, first out): 1 2 3
"""
