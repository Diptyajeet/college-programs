"""
Program : Sliding window: longest substring without repeating letters
Idea    : Grow the window to the right. When a letter repeats, move the left side past its last place.
Time    : O(n)
"""

text = "abcabcbb"
last = {}                           # last index of every character
start = 0
best = ""

for i, ch in enumerate(text):
    if ch in last and last[ch] >= start:
        start = last[ch] + 1        # jump past the repeated letter
    last[ch] = i

    if i - start + 1 > len(best):
        best = text[start:i + 1]

print("Text:", text)
print(f"Longest: {best}, length = {len(best)}")

"""
OUTPUT
------
Text: abcabcbb
Longest: abc, length = 3
"""
