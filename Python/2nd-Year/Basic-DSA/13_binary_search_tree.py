"""
Program : Binary search tree: insert, search, delete
Idea    : Smaller values go left, bigger values go right. Inorder gives sorted order.
Time    : average O(log n), worst O(n)
"""

class Node:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None


def insert(root, data):
    if root is None:
        return Node(data)           # empty place found
    if data < root.data:
        root.left = insert(root.left, data)
    elif data > root.data:
        root.right = insert(root.right, data)
    return root


def search(root, key):
    while root and root.data != key:
        root = root.left if key < root.data else root.right
    return root is not None


def delete_node(root, key):
    if root is None:
        return None
    if key < root.data:
        root.left = delete_node(root.left, key)
    elif key > root.data:
        root.right = delete_node(root.right, key)
    elif root.left is None:         # no child or only a right child
        return root.right
    elif root.right is None:        # only a left child
        return root.left
    else:
        # two children: copy the smallest value of the right side
        nxt = root.right
        while nxt.left:
            nxt = nxt.left
        root.data = nxt.data
        root.right = delete_node(root.right, nxt.data)
    return root


def inorder(root):
    if root:
        inorder(root.left)
        print(root.data, end=" ")
        inorder(root.right)


root = None
for x in [50, 30, 70, 20, 40, 60, 80]:
    root = insert(root, x)

print("Inorder (sorted):", end=" ")
inorder(root)
print("\nSearch 40:", "Found" if search(root, 40) else "Not found")
print("Search 45:", "Found" if search(root, 45) else "Not found")
root = delete_node(root, 50)
print("After deleting 50:", end=" ")
inorder(root)
print()

"""
OUTPUT
------
Inorder (sorted): 20 30 40 50 60 70 80
Search 40: Found
Search 45: Not found
After deleting 50: 20 30 40 60 70 80
"""
