"""
Program : OS: FCFS and SJF scheduling
Idea    : Turnaround = finish time - arrival (0 here), waiting = turnaround - burst. SJF runs the shortest job first.
Time    : FCFS O(n), SJF O(n log n) or O(n^2)
"""

def schedule(name, processes):
    time = 0
    total_wait = total_turn = 0
    print(name)
    print("Process  Burst  Waiting  Turnaround")
    for pid, burst in processes:
        waiting = time              # it waited until now
        time += burst               # now it runs completely
        total_wait += waiting
        total_turn += time
        print(f"{pid:<8} {burst:<6} {waiting:<8} {time}")
    n = len(processes)
    print(f"Average waiting = {total_wait / n:.2f}, "
          f"average turnaround = {total_turn / n:.2f}\n")


processes = [("P1", 6), ("P2", 8), ("P3", 7), ("P4", 3)]    # (name, burst time)
schedule("FCFS (First Come First Served)", processes)

# SJF is FCFS after sorting by burst time
processes.sort(key=lambda p: p[1])
schedule("SJF (Shortest Job First)", processes)

"""
OUTPUT
------
FCFS (First Come First Served)
Process  Burst  Waiting  Turnaround
P1       6      0        6
P2       8      6        14
P3       7      14       21
P4       3      21       24
Average waiting = 10.25, average turnaround = 16.25

SJF (Shortest Job First)
Process  Burst  Waiting  Turnaround
P4       3      0        3
P1       6      3        9
P3       7      9        16
P2       8      16       24
Average waiting = 7.00, average turnaround = 13.00
"""
