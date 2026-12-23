"""
Program : Celsius to Fahrenheit
Idea    : F = (9/5 x C) + 32. Be careful: 9/5 must be a decimal division.
Time    : O(1)
"""

def c2f(c):
    """Takes Celsius, gives back Fahrenheit."""
    return (9 / 5) * c + 32         # 9 / 5 is 1.8 in Python, so this is safe


c = float(input("Enter temperature in Celsius: "))
print(f"{c:.2f} C = {c2f(c):.2f} F")

"""
OUTPUT
------
Enter temperature in Celsius: 45
45.00 C = 113.00 F
"""
