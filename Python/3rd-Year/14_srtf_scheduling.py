"""
Program : OS: SRTF (preemptive SJF) scheduling
Idea    : At every moment, run the process with the shortest REMAINING time. A new short process can stop a long one.
Time    : O(total time x n), with a heap O(total time x log n)
"""

# name: (arrival time, burst time)
processes = {"P1": (0, 8), "P2": (1, 4), "P3": (2, 9), "P4": (3, 5)}
left = {name: burst for name, (_, burst) in processes.items()}  # time still needed
finish = {}
time = 0
running = None

print("Timeline:", end="")
while left:
    ready = [name for name in left if processes[name][0] <= time]
    if not ready:
        time += 1                       # nobody has arrived, the CPU is idle
        running = None
        continue
    # Choose again at every moment: who needs the least time?
    best = min(ready, key=lambda name: left[name])
    if best != running:
        print(f" [{time}] {best}", end="")
        running = best
    time += 1
    left[best] -= 1
    if left[best] == 0:
        finish[best] = time
        del left[best]
print(f" [{time}] end")

total_wait = total_turn = 0
print("Process  Arrival  Burst  Waiting  Turnaround")
for name, (arrival, burst) in processes.items():
    turnaround = finish[name] - arrival
    waiting = turnaround - burst
    total_wait += waiting
    total_turn += turnaround
    print(f"{name:<8} {arrival:<8} {burst:<6} {waiting:<8} {turnaround}")

n = len(processes)
print(f"Average waiting = {total_wait / n:.2f}, average turnaround = {total_turn / n:.2f}")

"""
OUTPUT
------
Timeline: [0] P1 [1] P2 [5] P4 [10] P1 [17] P3 [26] end
Process  Arrival  Burst  Waiting  Turnaround
P1       0        8      9        17
P2       1        4      0        4
P3       2        9      15       24
P4       3        5      2        7
Average waiting = 6.50, average turnaround = 13.00
"""
