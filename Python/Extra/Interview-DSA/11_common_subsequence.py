"""
Program : Longest common subsequence (DP)
Idea    : Same letter: take it (diagonal + 1). Different: best of skipping one letter.
Time    : O(n x m)
"""

a, b = "AGGTAB", "GXTXAYB"
n, m = len(a), len(b)
# d[i][j] = answer for the first i letters of a and j letters of b
d = [[0] * (m + 1) for _ in range(n + 1)]

for i in range(1, n + 1):
    for j in range(1, m + 1):
        if a[i - 1] == b[j - 1]:
            d[i][j] = d[i - 1][j - 1] + 1
        else:
            d[i][j] = max(d[i - 1][j], d[i][j - 1])

# Walk back from the last cell to collect the letters
result = ""
i, j = n, m
while i > 0 and j > 0:
    if a[i - 1] == b[j - 1]:
        result = a[i - 1] + result
        i -= 1
        j -= 1
    elif d[i - 1][j] >= d[i][j - 1]:
        i -= 1
    else:
        j -= 1

print("Words:", a, "and", b)
print("Longest common subsequence =", result)
print("Length =", d[n][m])

"""
OUTPUT
------
Words: AGGTAB and GXTXAYB
Longest common subsequence = GTAB
Length = 4
"""
