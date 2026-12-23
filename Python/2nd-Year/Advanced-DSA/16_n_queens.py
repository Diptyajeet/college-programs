"""
Program : 8 Queens problem (backtracking)
Idea    : Place one queen per row. If stuck, go back and move the previous queen.
Time    : O(n!) worst
"""

N = 8
queen = [0] * N                     # queen[row] = column of the queen
solutions = 0


def is_safe(row, col):
    for r in range(row):
        # same column, or same diagonal (row gap = column gap)
        if queen[r] == col or abs(queen[r] - col) == row - r:
            return False
    return True


def solve(row):
    global solutions
    if row == N:                    # all queens are placed
        solutions += 1
        if solutions == 1:          # print only the first board
            for col in queen:
                print(". " * col + "Q " + ". " * (N - col - 1))
        return
    for col in range(N):
        if is_safe(row, col):
            queen[row] = col
            solve(row + 1)          # coming back here = backtracking


solve(0)
print("Total solutions =", solutions)

"""
OUTPUT
------
Q . . . . . . .
. . . . Q . . .
. . . . . . . Q
. . . . . Q . .
. . Q . . . . .
. . . . . . Q .
. Q . . . . . .
. . . Q . . . .
Total solutions = 92
"""
