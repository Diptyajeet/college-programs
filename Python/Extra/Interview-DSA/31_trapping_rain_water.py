"""
Program : Trapping rain water using two pointers
Idea    : Water above a bar = lower one of the highest walls on its two sides - its own height.
Time    : O(n), extra space O(1)
"""

def trap(height):
    left, right = 0, len(height) - 1
    left_max = right_max = water = 0
    while left < right:
        if height[left] < height[right]:    # the left side is lower, so it decides
            left_max = max(left_max, height[left])
            water += left_max - height[left]
            left += 1
        else:
            right_max = max(right_max, height[right])
            water += right_max - height[right]
            right -= 1
    return water


for walls in ([0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1], [3, 0, 2, 0, 4]):
    print("Walls", *walls, end=": ")
    print("water =", trap(walls))

"""
OUTPUT
------
Walls 0 1 0 2 1 0 1 3 2 1 2 1: water = 6
Walls 3 0 2 0 4: water = 7
"""
