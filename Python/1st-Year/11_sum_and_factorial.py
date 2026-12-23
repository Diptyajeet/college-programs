"""
Program : Sum and factorial using three kinds of loops
Idea    : Sum starts from 0 and adds. Factorial starts from 1 and multiplies.
Time    : O(n)
"""

n = int(input("Enter a number: "))

# 1) for loop: best when we know how many times to repeat
total = 0
for i in range(1, n + 1):
    total += i
print("Sum using for loop =", total)

# 2) while loop: checks the condition BEFORE each round
fact = 1
i = 1
while i <= n:
    fact *= i
    i += 1                          # Python has no i++
print("Factorial using while loop =", fact)

# 3) Python has no do-while. "while True" with break does the same job
total = 0
i = 1
while True:
    total += i
    i += 1
    if i > n:
        break
print("Sum using do-while loop =", total)

"""
OUTPUT
------
Enter a number: 5
Sum using for loop = 15
Factorial using while loop = 120
Sum using do-while loop = 15
"""
