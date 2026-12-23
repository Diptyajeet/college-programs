"""
Program : OS: Round Robin scheduling
Idea    : Every process gets a small time slice (quantum) in turn.
Time    : O(total burst / quantum)
"""

from collections import deque

burst = {"P1": 24, "P2": 3, "P3": 3}
left = burst.copy()                 # time still needed
finish = {}
quantum = 4
time = 0

ready = deque(burst)                # processes waiting for the CPU
print("Gantt chart: 0", end="")
while ready:
    p = ready.popleft()
    run = min(left[p], quantum)
    time += run
    left[p] -= run
    print(f" [{p}] {time}", end="")
    if left[p] > 0:
        ready.append(p)             # not finished: go to the back of the queue
    else:
        finish[p] = time

total = 0
print("\n\nProcess  Burst  Waiting  Turnaround")
for p in burst:
    waiting = finish[p] - burst[p]
    total += waiting
    print(f"{p:<8} {burst[p]:<6} {waiting:<8} {finish[p]}")
print(f"Average waiting = {total / len(burst):.2f}")

"""
OUTPUT
------
Gantt chart: 0 [P1] 4 [P2] 7 [P3] 10 [P1] 14 [P1] 18 [P1] 22 [P1] 26 [P1] 30

Process  Burst  Waiting  Turnaround
P1       24     6        30
P2       3      4        7
P3       3      7        10
Average waiting = 5.67
"""
