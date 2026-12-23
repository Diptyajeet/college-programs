"""
Program : Doubly linked list
Idea    : Each node knows both its next AND its previous node, so we can walk both ways.
Time    : insert at end O(1) with tail
"""

class Node:
    def __init__(self, data):
        self.data = data
        self.prev = None
        self.next = None


class DoublyList:
    def __init__(self):
        self.head = None
        self.tail = None

    def insert_end(self, data):
        node = Node(data)
        node.prev = self.tail       # the old last node is before it
        if self.tail is None:
            self.head = node        # first node of the list
        else:
            self.tail.next = node
        self.tail = node

    def delete_value(self, data):
        p = self.head
        while p and p.data != data:
            p = p.next
        if p is None:
            return

        if p.prev:                  # join the left side
            p.prev.next = p.next
        else:
            self.head = p.next
        if p.next:                  # join the right side
            p.next.prev = p.prev
        else:
            self.tail = p.prev

    def display(self):
        print("Forward: ", end="")
        p = self.head
        while p:
            print("", p.data, end="")
            p = p.next
        print("\nBackward:", end="")
        p = self.tail
        while p:
            print("", p.data, end="")
            p = p.prev
        print()


items = DoublyList()
items.insert_end(10)
items.insert_end(20)
items.insert_end(30)
items.display()
print("Delete 20")
items.delete_value(20)
items.display()

"""
OUTPUT
------
Forward:  10 20 30
Backward: 30 20 10
Delete 20
Forward:  10 30
Backward: 30 10
"""
