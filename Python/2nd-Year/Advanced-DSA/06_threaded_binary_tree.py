"""
Program : Threaded binary tree
Idea    : An empty right link is used as a thread to the inorder successor, so no stack or recursion is needed.
Time    : traversal O(n), extra space O(1)
"""

class Node:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None
        self.is_thread = True       # True = right is a thread, not a child


def insert(root, data):
    node = Node(data)
    if root is None:
        return node

    p = root
    while True:
        if data < p.data:
            if p.left is None:
                p.left = node
                node.right = p          # the parent comes next in inorder
                return root
            p = p.left
        else:
            if p.is_thread:
                node.right = p.right    # take over the parent's thread
                p.right = node
                p.is_thread = False     # now it is a real child
                return root
            p = p.right


def leftmost(p):
    while p and p.left:             # p is None only for an empty tree
        p = p.left
    return p


def inorder(root):
    """No recursion and no stack."""
    p = leftmost(root)
    while p:
        print(p.data, end=" ")
        if p.is_thread:
            p = p.right                 # the thread goes directly to the next node
        else:
            p = leftmost(p.right)
    print()


root = None
for x in [20, 10, 30, 5, 15, 25]:
    root = insert(root, x)
print("Inorder using threads:", end=" ")
inorder(root)

"""
OUTPUT
------
Inorder using threads: 5 10 15 20 25 30
"""
