"""
Program : Valid brackets using a stack
Idea    : Push opening brackets. Each closing bracket must match the one on top.
Time    : O(n)
"""

def is_valid(s):
    pairs = {")": "(", "]": "[", "}": "{"}
    stack = []
    for ch in s:
        if ch not in pairs:         # not a closing one, so it opens
            stack.append(ch)
        elif not stack or stack.pop() != pairs[ch]:
            return False            # nothing to close, or wrong pair
    return not stack                # nothing may be left open


for s in ["{[()]}", "([)]", "((", ")"]:
    print(s, "is", "valid" if is_valid(s) else "not valid")

"""
OUTPUT
------
{[()]} is valid
([)] is not valid
(( is not valid
) is not valid
"""
