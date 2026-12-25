"""
Program : Check if two words are anagrams
Idea    : Same letters, same count. Add 1 for the first word, take 1 away for the second. All must be 0.
Time    : O(n)
"""

def is_anagram(s, t):
    count = {}
    for c in s:
        count[c] = count.get(c, 0) + 1      # letters of s add 1
    for c in t:
        count[c] = count.get(c, 0) - 1      # letters of t take 1 away
    # if some count is not 0, one word has more of that letter
    return all(x == 0 for x in count.values())


for s, t in [("listen", "silent"), ("hello", "world"), ("aab", "abb")]:
    print(f"{s}, {t}:", "anagram" if is_anagram(s, t) else "not anagram")
# Ready-made: Counter(s) == Counter(t) from collections

"""
OUTPUT
------
listen, silent: anagram
hello, world: not anagram
aab, abb: not anagram
"""
