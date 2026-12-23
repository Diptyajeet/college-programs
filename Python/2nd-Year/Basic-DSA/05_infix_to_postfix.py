"""
Program : Infix to postfix, then evaluate
Idea    : Operators wait in a stack until a weaker operator or ) arrives. Example uses single digits.
Time    : O(n)
"""

priority = {"+": 1, "-": 1, "*": 2, "/": 2, "(": 0}


def to_postfix(infix):
    stack = []
    postfix = ""
    for ch in infix:
        if ch.isdigit():
            postfix += ch               # numbers go straight to output
        elif ch == "(":
            stack.append(ch)
        elif ch == ")":
            while stack[-1] != "(":
                postfix += stack.pop()
            stack.pop()                 # throw away "("
        else:
            # stronger or equal operators must come out first
            while stack and priority[stack[-1]] >= priority[ch]:
                postfix += stack.pop()
            stack.append(ch)
    while stack:
        postfix += stack.pop()
    return postfix


def evaluate(postfix):
    stack = []
    for ch in postfix:
        if ch.isdigit():
            stack.append(int(ch))
            continue
        b = stack.pop()                 # second number comes out first
        a = stack.pop()
        if ch == "+":
            stack.append(a + b)
        elif ch == "-":
            stack.append(a - b)
        elif ch == "*":
            stack.append(a * b)
        else:
            stack.append(a // b)
    return stack[-1]


infix = "2+3*(7-4)/1"
postfix = to_postfix(infix)
print("Infix:  ", infix)
print("Postfix:", postfix)
print("Value:  ", evaluate(postfix))

"""
OUTPUT
------
Infix:   2+3*(7-4)/1
Postfix: 2374-*1/+
Value:   11
"""
