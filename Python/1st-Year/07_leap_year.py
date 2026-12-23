"""
Program : Leap year check
Idea    : Leap if divisible by 4 but not by 100, OR divisible by 400.
Time    : O(1)
"""

year = int(input("Enter a year: "))

if (year % 4 == 0 and year % 100 != 0) or year % 400 == 0:
    print(year, "is a leap year")
else:
    print(year, "is not a leap year")

"""
OUTPUT
------
Enter a year: 2024
2024 is a leap year
"""
