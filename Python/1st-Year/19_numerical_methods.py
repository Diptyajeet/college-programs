"""
Program : Root finding, differentiation and integration
Idea    : Bisection halves the interval, Newton follows the tangent, Trapezoidal and Simpson add small areas. f(x) = x^3 - x - 2
Time    : O(n)
"""

def f(x):
    return x ** 3 - x - 2


def df(x):                      # derivative of f
    return 3 * x ** 2 - 1


def bisection(a, b):
    """The root is between a and b, because f(a), f(b) have opposite signs."""
    while b - a > 0.00001:
        mid = (a + b) / 2
        if f(a) * f(mid) <= 0:
            b = mid             # root is in the left half
        else:
            a = mid             # root is in the right half
    return (a + b) / 2


def newton_raphson(x):
    for _ in range(20):
        next_x = x - f(x) / df(x)
        if abs(next_x - x) < 0.00001:
            return next_x
        x = next_x
    return x


def trapezoidal(a, b, n):
    h = (b - a) / n
    total = f(a) + f(b)
    for i in range(1, n):
        total += 2 * f(a + i * h)
    return total * h / 2


def simpson(a, b, n):           # n must be even
    h = (b - a) / n
    total = f(a) + f(b)
    for i in range(1, n):
        total += (2 if i % 2 == 0 else 4) * f(a + i * h)
    return total * h / 3


h = 0.001
print(f"Root by Bisection      = {bisection(1, 2):.4f}")
print(f"Root by Newton-Raphson = {newton_raphson(1.5):.4f}")
print(f"Slope of f at x = 2    = {(f(2 + h) - f(2 - h)) / (2 * h):.4f}")
print(f"Area 2 to 4 Trapezoidal = {trapezoidal(2, 4, 100):.4f}")
print(f"Area 2 to 4 Simpson     = {simpson(2, 4, 100):.4f}")

"""
OUTPUT
------
Root by Bisection      = 1.5214
Root by Newton-Raphson = 1.5214
Slope of f at x = 2    = 11.0000
Area 2 to 4 Trapezoidal = 50.0012
Area 2 to 4 Simpson     = 50.0000
"""
