"""
Program : NLP: minimum edit distance (spell checking)
Idea    : Fewest inserts, deletes and replaces needed to turn one word into another.
Time    : O(n x m)
"""

def edit_distance(a, b):
    """d[i][j] = changes needed for the first i letters of a, j letters of b"""
    n, m = len(a), len(b)
    d = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(n + 1):
        for j in range(m + 1):
            if i == 0:
                d[i][j] = j                     # insert all letters
            elif j == 0:
                d[i][j] = i                     # delete all letters
            elif a[i - 1] == b[j - 1]:
                d[i][j] = d[i - 1][j - 1]       # same letter: no cost
            else:
                d[i][j] = 1 + min(d[i - 1][j],          # delete
                                  d[i][j - 1],          # insert
                                  d[i - 1][j - 1])      # replace
    return d[n][m]


words = ["python", "program", "pointer"]
typed = "progam"
for word in words:
    print(typed, "->", word, "=", edit_distance(typed, word))

best = min(words, key=lambda word: edit_distance(typed, word))
print(f"Did you mean: {best}?")

"""
OUTPUT
------
progam -> python = 5
progam -> program = 1
progam -> pointer = 6
Did you mean: program?
"""
