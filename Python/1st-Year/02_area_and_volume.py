"""
Program : Area of rectangle and circle, volume of cylinder
Idea    : Rectangle = l x w, circle = pi x r x r, cylinder = circle area x height.
Time    : O(1)
"""

import math

# split() cuts the text at spaces, map(int, ...) converts each part
length, width = map(int, input("Enter length and width of the rectangle: ").split())
print("Area of rectangle =", length * width)

radius, height = map(float, input("Enter radius and height of the cylinder: ").split())
area = math.pi * radius ** 2            # ** means power
volume = area * height                  # reuse the circle area

print(f"Area of circle = {area:.2f}")   # :.2f = 2 digits after the point
print(f"Volume of cylinder = {volume:.2f}")

"""
OUTPUT
------
Enter length and width of the rectangle: 5 3
Area of rectangle = 15
Enter radius and height of the cylinder: 7 10
Area of circle = 153.94
Volume of cylinder = 1539.38
"""
