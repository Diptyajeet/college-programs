"""
Program : Number of islands (DFS on a grid)
Idea    : Find land, then visit all land joined to it. Each new start is a new island.
Time    : O(rows x columns)
"""

grid = [                            # 1 = land, 0 = water
    [1, 1, 0, 0, 0],
    [1, 0, 0, 1, 1],
    [0, 0, 0, 1, 0],
    [0, 1, 0, 0, 0],
]
ROWS, COLS = len(grid), len(grid[0])


def sink(r, c):
    if not (0 <= r < ROWS and 0 <= c < COLS) or grid[r][c] == 0:
        return                      # outside, or water
    grid[r][c] = 0                  # mark as visited
    sink(r - 1, c)
    sink(r + 1, c)
    sink(r, c - 1)
    sink(r, c + 1)


islands = 0
for r in range(ROWS):
    for c in range(COLS):
        if grid[r][c] == 1:
            islands += 1            # new land means a new island
            sink(r, c)
print("Number of islands =", islands)

"""
OUTPUT
------
Number of islands = 3
"""
