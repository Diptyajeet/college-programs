"""
Program : OS: Banker's algorithm (deadlock avoidance)
Idea    : Find an order in which every process can finish with the available resources.
Time    : O(n^2 x m)
"""

# row = process, column = resource type
allocated = [[0, 1, 0], [2, 0, 0], [3, 0, 2], [2, 1, 1], [0, 0, 2]]
maximum = [[7, 5, 3], [3, 2, 2], [9, 0, 2], [2, 2, 2], [4, 3, 3]]
available = [3, 3, 2]
order = []

progress = True
while progress:
    progress = False
    for i in range(len(allocated)):
        if i in order:
            continue                # already finished
        # need = maximum - allocated
        need = [m - a for m, a in zip(maximum[i], allocated[i])]
        if all(n <= free for n, free in zip(need, available)):
            # it can run, finish, and return everything it holds
            available = [free + a for free, a in zip(available, allocated[i])]
            order.append(i)
            progress = True

if len(order) == len(allocated):
    print("System is safe")
    print("Safe order:", *[f"P{i}" for i in order])
else:
    print("System is NOT safe (deadlock possible)")

"""
OUTPUT
------
System is safe
Safe order: P1 P3 P4 P0 P2
"""
