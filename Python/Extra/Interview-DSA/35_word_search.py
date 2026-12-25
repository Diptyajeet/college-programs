"""
Program : Word search in a grid (backtracking)
Idea    : From every cell, go in 4 directions. Mark a used cell, and unmark it when we come back.
Time    : O(cells * 3^length)
"""

# i = the letter of the word that we need now
def search(grid, r, c, word, i):
    if i == len(word):
        return True                     # all letters found
    if not (0 <= r < len(grid) and 0 <= c < len(grid[0])) or grid[r][c] != word[i]:
        return False

    grid[r][c] = "#"                    # do not use this cell twice
    found = (search(grid, r + 1, c, word, i + 1) or search(grid, r - 1, c, word, i + 1)
             or search(grid, r, c + 1, word, i + 1) or search(grid, r, c - 1, word, i + 1))
    grid[r][c] = word[i]                # backtrack
    return found


def exists(grid, word):
    for r in range(len(grid)):
        for c in range(len(grid[0])):
            if search(grid, r, c, word, 0):     # try every cell as the start
                return True
    return False


grid = [list("ABCE"), list("SFCS"), list("ADEE")]
for row in grid:
    print("".join(row))
for word in ("ABCCED", "SEE", "ABCB"):          # ABCB needs the same B twice
    print(f"{word}:", "found" if exists(grid, word) else "not found")

"""
OUTPUT
------
ABCE
SFCS
ADEE
ABCCED: found
SEE: found
ABCB: not found
"""
