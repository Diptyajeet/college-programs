"""
Program : Multiplication table: forward, reverse and sum
Idea    : One loop counts up, one counts down, and a running total adds the values.
Time    : O(1), always 10 rows
"""

n = int(input("Enter a number: "))
total = 0

print(f"Table of {n}:")
for i in range(1, 11):              # 1 to 10, because 11 is not included
    print(f"{n} x {i} = {n * i}")
    total += n * i                  # same as total = total + n * i

print("Reverse:", end="")           # end="" stays on the same line
for i in range(10, 0, -1):          # -1 means count down
    print("", n * i, end="")

print("\nSum of the table =", total)

"""
OUTPUT
------
Enter a number: 7
Table of 7:
7 x 1 = 7
7 x 2 = 14
7 x 3 = 21
7 x 4 = 28
7 x 5 = 35
7 x 6 = 42
7 x 7 = 49
7 x 8 = 56
7 x 9 = 63
7 x 10 = 70
Reverse: 70 63 56 49 42 35 28 21 14 7
Sum of the table = 385
"""
