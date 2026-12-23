"""
Program : Subsets and permutations (recursion)
Idea    : Subsets: take or skip each item. Permutations: try every item in every place.
Time    : O(2^n) and O(n!)
"""

def subsets(s, i=0, chosen=""):
    if i == len(s):
        print(" {" + chosen + "}", end="")
        return
    subsets(s, i + 1, chosen + s[i])        # take it
    subsets(s, i + 1, chosen)               # skip it


def permutations(left, word=""):            # left = letters not used yet
    if not left:
        print("", word, end="")
        return
    for i in range(len(left)):
        permutations(left[:i] + left[i + 1:], word + left[i])


print("Subsets of abc:", end="")
subsets("abc")
print("\nPermutations of abc:", end="")
permutations("abc")
print()
# Ready-made: combinations and permutations in the itertools module

"""
OUTPUT
------
Subsets of abc: {abc} {ab} {ac} {a} {bc} {b} {c} {}
Permutations of abc: abc acb bac bca cab cba
"""
