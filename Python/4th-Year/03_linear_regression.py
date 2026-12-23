"""
Program : ML: linear regression
Idea    : Find the straight line y = mx + c with the smallest squared error.
Time    : O(n)
"""

hours = [1, 2, 3, 4, 5]
marks = [35, 45, 50, 62, 68]
n = len(hours)

sx = sum(hours)
sy = sum(marks)
sxy = sum(x * y for x, y in zip(hours, marks))
sxx = sum(x * x for x in hours)

# Least squares formulas
m = (n * sxy - sx * sy) / (n * sxx - sx * sx)
c = (sy - m * sx) / n

print(f"Line: marks = {m:.2f} x hours + {c:.2f}")
print(f"Prediction for 6 hours = {m * 6 + c:.2f}")

"""
OUTPUT
------
Line: marks = 8.30 x hours + 27.10
Prediction for 6 hours = 76.90
"""
