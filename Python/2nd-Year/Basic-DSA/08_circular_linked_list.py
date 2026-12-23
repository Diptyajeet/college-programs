"""
Program : Circular linked list
Idea    : The last node points back to the first node, so there is no end.
Time    : insert O(1) with last pointer
"""

class Node:
    def __init__(self, data):
        self.data = data
        self.next = self            # one node points to itself


class CircularList:
    def __init__(self):
        self.last = None            # last.next is always the first node

    def insert_end(self, data):
        node = Node(data)
        if self.last:
            node.next = self.last.next
            self.last.next = node
        self.last = node

    def delete_first(self):
        if self.last is None:
            return
        first = self.last.next
        if first is self.last:
            self.last = None        # it was the only node
        else:
            self.last.next = first.next

    def display(self):
        if self.last is None:
            print("List is empty")
            return
        first = self.last.next
        p = first
        while True:
            print(p.data, end=" -> ")
            p = p.next
            if p is first:          # we are back at the start
                break
        print(f"(back to {first.data})")


items = CircularList()
items.insert_end(10)
items.insert_end(20)
items.insert_end(30)
items.display()
print("Delete the first node")
items.delete_first()
items.display()

"""
OUTPUT
------
10 -> 20 -> 30 -> (back to 10)
Delete the first node
20 -> 30 -> (back to 20)
"""
