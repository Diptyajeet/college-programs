"""
Program : AVL tree (self-balancing BST)
Idea    : If the left and right heights differ by more than 1, rotate to balance again.
Time    : O(log n)
"""

class Node:
    def __init__(self, data):
        self.data = data
        self.height = 1
        self.left = None
        self.right = None


def height(n):
    return n.height if n else 0


def update(n):
    n.height = 1 + max(height(n.left), height(n.right))


def rotate_right(y):
    x = y.left                      # x moves up, y moves down to the right
    y.left = x.right
    x.right = y
    update(y)
    update(x)
    return x


def rotate_left(x):
    y = x.right                     # y moves up, x moves down to the left
    x.right = y.left
    y.left = x
    update(x)
    update(y)
    return y


def insert(root, data):
    if root is None:
        return Node(data)
    if data < root.data:
        root.left = insert(root.left, data)
    elif data > root.data:
        root.right = insert(root.right, data)
    else:
        return root

    update(root)
    balance = height(root.left) - height(root.right)

    if balance > 1:                             # left side is too tall
        if data > root.left.data:               # LR case: extra rotation
            root.left = rotate_left(root.left)
        return rotate_right(root)               # LL case
    if balance < -1:                            # right side is too tall
        if data < root.right.data:              # RL case: extra rotation
            root.right = rotate_right(root.right)
        return rotate_left(root)                # RR case
    return root


def preorder(root):
    if root:
        print(root.data, end=" ")
        preorder(root.left)
        preorder(root.right)


root = None
for x in [10, 20, 30, 40, 50, 25]:
    root = insert(root, x)

print("Preorder:", end=" ")
preorder(root)
print(f"\nRoot = {root.data}, Height = {root.height}")
print("(A normal BST would have height 5)")

"""
OUTPUT
------
Preorder: 30 20 10 25 40 50
Root = 30, Height = 3
(A normal BST would have height 5)
"""
