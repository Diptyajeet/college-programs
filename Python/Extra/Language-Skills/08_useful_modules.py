"""
Program : Useful modules: Counter, defaultdict, itertools
Idea    : Python already has tools for counting, grouping and combinations.
Time    : counting O(n)
"""

import math
import random
from collections import Counter, defaultdict
from datetime import date, timedelta
from itertools import combinations, product

# Counter: counts everything
count = Counter("mississippi")
print("Most common:", count.most_common(2))

# defaultdict: a missing key starts with an empty list
groups = defaultdict(list)
for word in ["apple", "ant", "ball", "bat", "cat"]:
    groups[word[0]].append(word)
print("Groups:", dict(groups))

# itertools: ready-made loops
print("Pairs:", *["".join(p) for p in combinations("ABC", 2)])
print("Two coins:", *["".join(p) for p in product("HT", repeat=2)])

# datetime: calculate with dates
start = date(2024, 2, 28)
print("Two days later:", start + timedelta(days=2))     # 2024 is a leap year

# math
print("gcd =", math.gcd(12, 18), " sqrt =", math.sqrt(49), " 5! =", math.factorial(5))

# random: the numbers change every run, so we only check the range
dice = random.randint(1, 6)
print("Dice is between 1 and 6:", 1 <= dice <= 6)

# enumerate = index + value, zip = two lists together
for i, (name, mark) in enumerate(zip(["Amit", "Priya"], [78, 91]), start=1):
    print(i, name, mark)

"""
OUTPUT
------
Most common: [('i', 4), ('s', 4)]
Groups: {'a': ['apple', 'ant'], 'b': ['ball', 'bat'], 'c': ['cat']}
Pairs: AB AC BC
Two coins: HH HT TH TT
Two days later: 2024-03-01
gcd = 6  sqrt = 7.0  5! = 120
Dice is between 1 and 6: True
1 Amit 78
2 Priya 91
"""
