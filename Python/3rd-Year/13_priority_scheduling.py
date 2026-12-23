"""
Program : OS: Priority scheduling
Idea    : The CPU always takes the most important process first. Here a smaller number = more important.
Time    : O(n log n) or O(n^2)
"""

# (name, burst time, priority). Smaller number = more important
processes = [("P1", 10, 3), ("P2", 1, 1), ("P3", 2, 4), ("P4", 1, 5), ("P5", 5, 2)]

# Equal priorities keep their order (first come first served)
processes.sort(key=lambda p: p[2])

time = 0
total_wait = total_turn = 0
print("Process  Priority  Burst  Waiting  Turnaround")
for name, burst, priority in processes:
    waiting = time
    time += burst
    total_wait += waiting
    total_turn += time
    print(f"{name:<8} {priority:<9} {burst:<6} {waiting:<8} {time}")

n = len(processes)
print(f"Average waiting = {total_wait / n:.2f}, average turnaround = {total_turn / n:.2f}")

# Problem: starvation. If important processes keep coming, P4 never runs.
# Solution: aging. Raise the priority of a process that waits for long.

"""
OUTPUT
------
Process  Priority  Burst  Waiting  Turnaround
P2       1         1      0        1
P5       2         5      1        6
P1       3         10     6        16
P3       4         2      16       18
P4       5         1      18       19
Average waiting = 8.20, average turnaround = 12.00
"""
