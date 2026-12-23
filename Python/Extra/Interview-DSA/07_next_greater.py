"""
Program : Next greater element using a stack
Idea    : The stack keeps numbers still waiting for a bigger one.
Time    : O(n)
"""

a = [4, 5, 2, 10, 8, 12]
answer = [-1] * len(a)              # -1 until we find a bigger one
stack = []                          # indexes still waiting for an answer

for i, x in enumerate(a):
    # x is the answer for every smaller number on the stack
    while stack and a[stack[-1]] < x:
        answer[stack.pop()] = x
    stack.append(i)

for x, bigger in zip(a, answer):
    print(x, "->", bigger)
print("(-1 means no greater element)")

"""
OUTPUT
------
4 -> 5
5 -> 10
2 -> 10
10 -> 12
8 -> 12
12 -> -1
(-1 means no greater element)
"""
