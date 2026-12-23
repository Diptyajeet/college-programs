"""
Program : Tree traversal: recursive and non-recursive
Idea    : Inorder = Left Root Right, Preorder = Root Left Right, Postorder = Left Right Root.
Time    : O(n)
"""

class Node:
    def __init__(self, data, left=None, right=None):
        self.data = data
        self.left = left
        self.right = right


def inorder(root):
    if root:
        inorder(root.left)
        print(root.data, end=" ")
        inorder(root.right)


def preorder(root):
    if root:
        print(root.data, end=" ")
        preorder(root.left)
        preorder(root.right)


def postorder(root):
    if root:
        postorder(root.left)
        postorder(root.right)
        print(root.data, end=" ")


def inorder_stack(root):
    """Our own stack does the job that recursion did for us."""
    stack = []
    while root or stack:
        while root:                 # go left as far as possible
            stack.append(root)
            root = root.left
        root = stack.pop()
        print(root.data, end=" ")
        root = root.right


#        1
#       / \
#      2   3
#     / \
#    4   5
root = Node(1, Node(2, Node(4), Node(5)), Node(3))

print("Inorder:  ", end=" ")
inorder(root)
print("\nPreorder: ", end=" ")
preorder(root)
print("\nPostorder:", end=" ")
postorder(root)
print("\nInorder without recursion:", end=" ")
inorder_stack(root)
print()

"""
OUTPUT
------
Inorder:   4 2 5 1 3
Preorder:  1 2 4 5 3
Postorder: 4 5 2 3 1
Inorder without recursion: 4 2 5 1 3
"""
