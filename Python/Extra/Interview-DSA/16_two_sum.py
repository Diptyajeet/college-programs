"""
Program : Two sum using a hash table
Idea    : For every number, look for its partner (target - number) in a hash table of the numbers before it.
Time    : O(n) on average
"""

def two_sum(a, target):
    position = {}                       # number -> where we saw it
    for j, x in enumerate(a):
        if target - x in position:      # we saw the partner before
            return position[target - x], j
        position[x] = j                 # remember this number
    return None


a = [8, 3, 11, 5, 2]
print("Array:", *a)
for target in (7, 16, 6):               # for 6: 3 + 3 uses the same number twice
    pair = two_sum(a, target)
    if pair:
        print(f"Target {target}: positions {pair[0]} and {pair[1]}")
    else:
        print(f"Target {target}: no pair")

"""
OUTPUT
------
Array: 8 3 11 5 2
Target 7: positions 3 and 4
Target 16: positions 2 and 3
Target 6: no pair
"""
