"""
Program : Lowest common ancestor in a binary tree
Idea    : If the two nodes are on different sides of a node, that node is the answer.
Time    : O(n)
"""

class Node:
    def __init__(self, data, left=None, right=None):
        self.data = data
        self.left = left
        self.right = right


# Both numbers must be in the tree
def lca(root, a, b):
    if root is None or root.data in (a, b):
        return root
    left = lca(root.left, a, b)
    right = lca(root.right, a, b)
    if left and right:
        return root                     # one on each side: they meet here
    return left or right


#         3
#       /   \
#      5     1
#     / \   / \
#    6   2 0   8
#       / \
#      7   4
root = Node(3, Node(5, Node(6), Node(2, Node(7), Node(4))), Node(1, Node(0), Node(8)))
for a, b in ((6, 4), (7, 8), (5, 4)):   # 5 is above 4, so the last answer is 5
    print(f"LCA of {a} and {b} =", lca(root, a, b).data)

"""
OUTPUT
------
LCA of 6 and 4 = 5
LCA of 7 and 8 = 3
LCA of 5 and 4 = 5
"""
