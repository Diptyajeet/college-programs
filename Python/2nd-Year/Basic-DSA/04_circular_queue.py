"""
Program : Circular queue using an array
Idea    : FIFO: First In, First Out. After the last index we go back to 0 using %.
Time    : enqueue, dequeue O(1)
"""

class CircularQueue:
    def __init__(self, size):
        self.size = size
        self.data = [None] * size
        self.front = 0
        self.count = 0              # how many elements are inside

    def enqueue(self, value):
        if self.count == self.size:
            print(f"Enqueue {value}: Queue is full")
            return
        rear = (self.front + self.count) % self.size    # % goes back to 0
        self.data[rear] = value
        self.count += 1
        print(f"Enqueue {value} at index {rear}")

    def dequeue(self):
        if self.count == 0:
            print("Dequeue: Queue is empty")
            return
        print("Dequeue", self.data[self.front])
        self.front = (self.front + 1) % self.size
        self.count -= 1

    def display(self):
        print("Queue:", end="")
        for i in range(self.count):
            print("", self.data[(self.front + i) % self.size], end="")
        print()


q = CircularQueue(4)
for i in range(1, 6):
    q.enqueue(i * 10)               # the 5th one does not fit
q.dequeue()
q.dequeue()
q.enqueue(50)                       # goes to index 0: that is "circular"
q.display()

"""
OUTPUT
------
Enqueue 10 at index 0
Enqueue 20 at index 1
Enqueue 30 at index 2
Enqueue 40 at index 3
Enqueue 50: Queue is full
Dequeue 10
Dequeue 20
Enqueue 50 at index 0
Queue: 30 40 50
"""
