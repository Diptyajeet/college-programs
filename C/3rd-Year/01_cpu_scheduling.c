/*
 * Program : OS: FCFS and SJF scheduling
 * Idea    : Turnaround = finish time - arrival (0 here), waiting = turnaround - burst. SJF runs the shortest job first.
 * Time    : FCFS O(n), SJF O(n log n) or O(n^2)
 */

#include <stdio.h>
#define N 4

struct Process
{
    int id, burst;                  // burst = CPU time it needs
};

void schedule(const char *name, struct Process p[])
{
    int time = 0;
    float total_wait = 0, total_turn = 0;

    printf("%s\nProcess  Burst  Waiting  Turnaround\n", name);
    for (int i = 0; i < N; i++)
    {
        int waiting = time;         // it waited until now
        time += p[i].burst;         // now it runs completely
        total_wait += waiting;
        total_turn += time;
        printf("P%-7d %-6d %-8d %d\n", p[i].id, p[i].burst, waiting, time);
    }
    printf("Average waiting = %.2f, ", total_wait / N);
    printf("average turnaround = %.2f\n\n", total_turn / N);
}

int main()
{
    struct Process p[N] = {{1, 6}, {2, 8}, {3, 7}, {4, 3}};
    schedule("FCFS (First Come First Served)", p);

    // SJF is FCFS after sorting by burst time
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - 1 - i; j++)
            if (p[j].burst > p[j + 1].burst)
            {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
    schedule("SJF (Shortest Job First)", p);
    return 0;
}

/*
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
*/
