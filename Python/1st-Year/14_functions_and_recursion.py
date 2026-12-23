"""
Program : Functions and recursion
Idea    : A function is a reusable block. A recursive function calls itself until it reaches a base case.
Time    : sum O(n), fibonacci O(2^n)
"""

def average(a, b, c):
    return (a + b + c) / 3


def force(mass, g=9.8):             # g has a default value
    """Force of gravity: F = m x g"""
    return mass * g


def sum_natural(n):
    """1 + 2 + ... + n  =  (sum up to n-1) + n"""
    if n <= 0:                      # base case: stops the recursion
        return 0
    return sum_natural(n - 1) + n


def fibonacci(n):
    """Series: 0 1 1 2 3 5 8 ...  each term = sum of the previous two"""
    if n <= 1:
        return 0                    # 1st term
    if n == 2:
        return 1                    # 2nd term
    return fibonacci(n - 1) + fibonacci(n - 2)


n = int(input("Enter n: "))
print(f"Average of 4, 8, 9 = {average(4, 8, 9):.2f}")
print(f"Force on 10 kg = {force(10):.2f} N")
print(f"Sum of first {n} numbers =", sum_natural(n))
print("Fibonacci series:", end="")
for i in range(1, n + 1):
    print("", fibonacci(i), end="")
print()

"""
OUTPUT
------
Enter n: 7
Average of 4, 8, 9 = 7.00
Force on 10 kg = 98.00 N
Sum of first 7 numbers = 28
Fibonacci series: 0 1 1 2 3 5 8
"""
