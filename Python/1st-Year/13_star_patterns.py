"""
Program : Star patterns
Idea    : Outer loop = rows. Inner loops = spaces and stars inside one row.
Time    : O(n^2)
"""

n = int(input("Enter number of rows: "))

# "*" * 3 gives "***", so we do not need an inner loop

print("\n1) Triangle")
for i in range(1, n + 1):
    print("*" * i)

print("\n2) Odd stars (1, 3, 5...)")
for i in range(n):
    print("*" * (2 * i + 1))

print("\n3) Right-aligned triangle")
for i in range(1, n + 1):
    print("  " * (n - i) + "* " * i)       # spaces first, then stars

print("\n4) Pyramid")
for i in range(1, n + 1):
    print(" " * (n - i) + "* " * i)

print("\n5) Upside-down pyramid")
for i in range(n, 0, -1):
    print(" " * (n - i) + "* " * i)

print("\n6) Upside-down right-aligned triangle")
for i in range(n, 0, -1):
    print("  " * (n - i) + "* " * i)

"""
OUTPUT
------
Enter number of rows: 4

1) Triangle
*
**
***
****

2) Odd stars (1, 3, 5...)
*
***
*****
*******

3) Right-aligned triangle
      *
    * *
  * * *
* * * *

4) Pyramid
   *
  * *
 * * *
* * * *

5) Upside-down pyramid
* * * *
 * * *
  * *
   *

6) Upside-down right-aligned triangle
* * * *
  * * *
    * *
      *
"""
