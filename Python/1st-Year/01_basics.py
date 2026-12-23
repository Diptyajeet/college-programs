"""
Program : First steps: print, expressions, remainder
Idea    : Store values in variables, calculate with them, and use % to test divisibility.
Time    : O(1)
"""

a = 10                      # no need to write int, Python finds the type
b = 25
print("The two numbers are:", a, "and", b)

# / always gives a decimal answer in Python, // gives a whole number
print("3.0 / 8 - 2 =", 3.0 / 8 - 2)
print("7 / 2 =", 7 / 2, " but 7 // 2 =", 7 // 2)

# * and / are done first, then + and -
x, y, z, k = 2, 3, 3, 1     # many values in one line
print("3 * x // y - z + k =", 3 * x // y - z + k)

number = int(input("Enter a number: "))     # input() gives text, int() converts it

if number % 96 == 0:        # remainder 0 means divisible
    print(number, "is divisible by 96")
else:
    print(number, "is not divisible by 96")

"""
OUTPUT
------
The two numbers are: 10 and 25
3.0 / 8 - 2 = -1.625
7 / 2 = 3.5  but 7 // 2 = 3
3 * x // y - z + k = 0
Enter a number: 192
192 is divisible by 96
"""
