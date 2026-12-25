"""
Program : Height and diameter of a binary tree
Idea    : The longest path that turns at a node = height of its left side + height of its right side.
Time    : O(n)
"""

class Node:
    def __init__(self, data, left=None, right=None):
        self.data = data
        self.left = left
        self.right = right


# Returns (height in nodes, longest path in edges)
def measure(root):
    if root is None:
        return 0, 0
    left, best_left = measure(root.left)
    right, best_right = measure(root.right)
    # the best path turns at this node, or it is inside one side
    return 1 + max(left, right), max(left + right, best_left, best_right)


#         1
#        / \
#       2   3
#      / \
#     4   5
#    /     \
#   6       7
root = Node(1, Node(2, Node(4, Node(6)), Node(5, None, Node(7))), Node(3))
height, diameter = measure(root)
print("Height:", height)
print("Diameter:", diameter, "edges")   # 6 4 2 5 7, it does not use the root

"""
OUTPUT
------
Height: 4
Diameter: 4 edges
"""
