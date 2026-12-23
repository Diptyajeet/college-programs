"""
Program : Singly linked list: insert, delete, reverse
Idea    : Each node stores data and the link to the next node.
Time    : insert at start O(1), others O(n)
"""

class Node:
    def __init__(self, data):
        self.data = data
        self.next = None            # None = points to nothing


class LinkedList:
    def __init__(self):
        self.head = None

    def insert_start(self, data):
        node = Node(data)
        node.next = self.head
        self.head = node

    def insert_end(self, data):
        if self.head is None:
            self.head = Node(data)
            return
        p = self.head
        while p.next:               # walk to the last node
            p = p.next
        p.next = Node(data)

    def delete_value(self, data):
        prev, p = None, self.head
        while p and p.data != data:
            prev, p = p, p.next
        if p is None:
            return                  # value is not in the list
        if prev is None:
            self.head = p.next      # deleting the first node
        else:
            prev.next = p.next      # jump over the node

    def reverse(self):
        prev, p = None, self.head
        while p:
            next_node = p.next      # save the rest of the list
            p.next = prev           # turn the arrow around
            prev = p
            p = next_node
        self.head = prev

    def display(self, message):
        print(message, end=" ")
        p = self.head
        while p:
            print(p.data, end=" -> ")
            p = p.next
        print("NULL")


items = LinkedList()
items.insert_end(20)
items.insert_end(30)
items.insert_end(40)
items.insert_start(10)
items.display("After insert:")
items.delete_value(30)
items.display("Delete 30:")
items.reverse()
items.display("Reversed:")

"""
OUTPUT
------
After insert: 10 -> 20 -> 30 -> 40 -> NULL
Delete 30: 10 -> 20 -> 40 -> NULL
Reversed: 40 -> 20 -> 10 -> NULL
"""
