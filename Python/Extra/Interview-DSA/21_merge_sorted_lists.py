"""
Program : Merge two sorted linked lists
Idea    : Compare the two first nodes, and join the smaller one to the answer.
Time    : O(n + m)
"""

class Node:
    def __init__(self, data, next=None):
        self.data = data
        self.next = next


def make_list(a):
    head = None
    for x in reversed(a):               # insert at the front, from last to first
        head = Node(x, head)
    return head


def merge(a, b):
    dummy = tail = Node(0)              # dummy saves us from a special first step
    while a and b:
        if a.data <= b.data:
            tail.next = a
            a = a.next
        else:
            tail.next = b
            b = b.next
        tail = tail.next
    tail.next = a or b                  # join what is left
    return dummy.next


def display(name, p):
    print(name + ":", end="")
    while p:
        print("", p.data, end="")
        p = p.next
    print()


a, b = make_list([1, 4, 6]), make_list([2, 3, 6, 9])
display("List A", a)
display("List B", b)
display("Merged", merge(a, b))          # uses the same nodes, no new list

"""
OUTPUT
------
List A: 1 4 6
List B: 2 3 6 9
Merged: 1 2 3 4 6 6 9
"""
