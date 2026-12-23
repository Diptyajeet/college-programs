"""
Program : Polynomial addition and multiplication
Idea    : Index = power, value = coefficient. So {5,0,3} means 5 + 3x^2.
Time    : add O(n), multiply O(n*m)
"""

def show(name, p):
    terms = []
    for power, value in enumerate(p):       # gives index and value together
        if value == 0:
            continue                        # skip empty terms
        terms.append(str(value) if power == 0 else f"{value}x^{power}")
    print(name, "=", " + ".join(terms))


a = [5, 0, 3]                       # 5 + 3x^2
b = [1, 2, 4]                       # 1 + 2x + 4x^2

total = [0] * 3
for i in range(3):
    total[i] = a[i] + b[i]          # add the same powers

product = [0] * (len(a) + len(b) - 1)
for i in range(len(a)):
    for j in range(len(b)):
        product[i + j] += a[i] * b[j]       # x^i * x^j = x^(i+j)

show("A", a)
show("B", b)
show("A + B", total)
show("A x B", product)

"""
OUTPUT
------
A = 5 + 3x^2
B = 1 + 2x^1 + 4x^2
A + B = 6 + 2x^1 + 7x^2
A x B = 5 + 10x^1 + 23x^2 + 6x^3 + 12x^4
"""
