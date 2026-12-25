"""
Program : Middle and k-th node from the end of a linked list
Idea    : Two pointers: one is 2 times faster (middle), or one starts k steps ahead (k-th from the end).
Time    : O(n), in one pass
"""

class Node:
    def __init__(self, data, next=None):
        self.data = data
        self.next = next


def middle(head):
    slow = fast = head
    while fast and fast.next:
        slow = slow.next                # 1 step
        fast = fast.next.next           # 2 steps
    return slow                         # fast is at the end, so slow is in the middle


# k = 1 is the last node. Returns None if the list is too short
def kth_from_end(head, k):
    first = second = head
    for _ in range(k):                  # first goes k steps ahead
        if first is None:
            return None
        first = first.next
    while first:                        # the gap stays k
        first = first.next
        second = second.next
    return second


head = None
for x in (60, 50, 40, 30, 20, 10):      # insert at the front
    head = Node(x, head)
print("List: 10 20 30 40 50 60")
print("Middle:", middle(head).data)     # 2 middles: we get the second one
print("2nd from the end:", kth_from_end(head, 2).data)
if kth_from_end(head, 7) is None:
    print("7th from the end: not found")

"""
OUTPUT
------
List: 10 20 30 40 50 60
Middle: 40
2nd from the end: 50
7th from the end: not found
"""
