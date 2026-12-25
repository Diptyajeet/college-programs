"""
Program : Largest rectangle in a histogram using a stack
Idea    : A bar can grow until a shorter bar on each side. A stack of rising bars finds both sides.
Time    : O(n)
"""

def largest_rectangle(height):
    stack = []                              # positions, their heights go up
    best = 0
    for i in range(len(height) + 1):
        now = height[i] if i < len(height) else 0       # height 0 at the end empties the stack
        while stack and height[stack[-1]] >= now:
            h = height[stack.pop()]                     # this bar cannot go further right
            left = stack[-1] if stack else -1           # the first shorter bar on the left
            best = max(best, h * (i - left - 1))
        stack.append(i)
    return best


for bars in ([2, 1, 5, 6, 2, 3], [2, 2, 2]):            # the first: 5 and 6, width 2
    print("Bars", *bars, end=": ")
    print("area =", largest_rectangle(bars))

"""
OUTPUT
------
Bars 2 1 5 6 2 3: area = 10
Bars 2 2 2: area = 6
"""
