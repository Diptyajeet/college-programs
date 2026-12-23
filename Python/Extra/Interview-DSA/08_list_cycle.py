"""
Program : Detect a cycle in a linked list (Floyd)
Idea    : Slow moves 1 step and fast moves 2 steps. If there is a loop, they must meet.
Time    : O(n), extra space O(1)
"""

class Node:
    def __init__(self, data):
        self.data = data
        self.next = None


def find_cycle(head):
    """Returns the node where the loop starts, or None."""
    slow = fast = head
    while fast and fast.next:
        slow = slow.next            # 1 step
        fast = fast.next.next       # 2 steps
        if slow is fast:
            # from head and from the meeting point, the distance to
            # the start of the loop is the same
            slow = head
            while slow is not fast:
                slow = slow.next
                fast = fast.next
            return slow
    return None                     # fast reached the end: no loop


nodes = [Node(i) for i in range(1, 6)]
for a, b in zip(nodes, nodes[1:]):  # 1 -> 2 -> 3 -> 4 -> 5
    a.next = b
print("Normal list:", "cycle" if find_cycle(nodes[0]) else "no cycle")

nodes[4].next = nodes[2]            # 5 points back to 3
start = find_cycle(nodes[0])
if start:
    print("After joining 5 to 3: cycle starts at", start.data)

"""
OUTPUT
------
Normal list: no cycle
After joining 5 to 3: cycle starts at 3
"""
