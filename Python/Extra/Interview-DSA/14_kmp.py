"""
Program : KMP string matching
Idea    : When letters do not match, use what we already know about the pattern, and never go back in the text.
Time    : O(n + m)
"""

def build_lps(pattern):
    """lps[i] = length of the longest start of the pattern that is also
    the end of pattern[0..i]. Example: ABAB -> 0 0 1 2"""
    lps = [0] * len(pattern)
    length = 0
    for i in range(1, len(pattern)):
        while length > 0 and pattern[i] != pattern[length]:
            length = lps[length - 1]        # try a shorter start
        if pattern[i] == pattern[length]:
            length += 1
        lps[i] = length
    return lps


def kmp(text, pattern):
    """Returns all start positions."""
    if not pattern:
        return []
    lps = build_lps(pattern)
    found = []
    matched = 0
    for i, ch in enumerate(text):           # i never goes back
        while matched > 0 and ch != pattern[matched]:
            matched = lps[matched - 1]      # keep the part that still fits
        if ch == pattern[matched]:
            matched += 1
        if matched == len(pattern):
            found.append(i - matched + 1)
            matched = lps[matched - 1]      # look for the next one
    return found


text, pattern = "ABABABCABAB", "ABAB"
print(f"Text: {text}, Pattern: {pattern}")
print("LPS table:", *build_lps(pattern))
print("Found at index:", *kmp(text, pattern))

"""
OUTPUT
------
Text: ABABABCABAB, Pattern: ABAB
LPS table: 0 0 1 2
Found at index: 0 2 7
"""
