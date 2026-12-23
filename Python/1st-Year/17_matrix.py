"""
Program : Matrix addition, multiplication and transpose
Idea    : Multiply: row of A x column of B, then add the products.
Time    : multiply O(n^3)
"""

def show(name, m):
    print(name)
    for row in m:
        for x in row:
            print(f"{x:4}", end="")     # :4 = use 4 places
        print()


a = [[1, 2], [3, 4]]
b = [[5, 6], [7, 8]]
N = 2

# make N rows of N zeros
total = [[0] * N for _ in range(N)]
product = [[0] * N for _ in range(N)]
transpose = [[0] * N for _ in range(N)]

for i in range(N):                      # i = row
    for j in range(N):                  # j = column
        total[i][j] = a[i][j] + b[i][j]
        transpose[j][i] = a[i][j]       # row becomes column
        for k in range(N):
            product[i][j] += a[i][k] * b[k][j]

show("A + B", total)
show("A x B", product)
show("Transpose of A", transpose)

"""
OUTPUT
------
A + B
   6   8
  10  12
A x B
  19  22
  43  50
Transpose of A
   1   3
   2   4
"""
