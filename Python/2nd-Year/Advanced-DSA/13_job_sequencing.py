"""
Program : Job sequencing with deadlines
Idea    : Take the most profitable job first and give it the latest free slot before its deadline.
Time    : O(n^2)
"""

# (name, deadline, profit)
jobs = [("A", 2, 100), ("B", 1, 19), ("C", 2, 27), ("D", 1, 25), ("E", 3, 15)]
jobs.sort(key=lambda job: job[2], reverse=True)     # highest profit first

slot = [None] * (len(jobs) + 1)             # slot[1] = hour 1, None = free
total = 0
for name, deadline, profit in jobs:
    for t in range(deadline, 0, -1):        # latest slot first
        if slot[t] is None:
            slot[t] = name
            total += profit
            break

print("Order:", *[name for name in slot if name])
print("Total profit =", total)

"""
OUTPUT
------
Order: C A E
Total profit = 142
"""
