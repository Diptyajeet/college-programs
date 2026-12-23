/*
 * Program : OS: SRTF (preemptive SJF) scheduling
 * Idea    : At every moment, run the process with the shortest REMAINING time. A new short process can stop a long one.
 * Time    : O(total time x n), with a heap O(total time x log n)
 */

#include <stdio.h>
#define N 4

struct Process
{
    int id, arrival, burst;
};

int main()
{
    struct Process p[N] = {{1, 0, 8}, {2, 1, 4}, {3, 2, 9}, {4, 3, 5}};
    int left[N], finish[N];         // left = time it still needs
    int done = 0, time = 0, running = -1;

    for (int i = 0; i < N; i++)
        left[i] = p[i].burst;

    printf("Timeline:");
    while (done < N)
    {
        // Choose again at every moment: who has arrived and needs the least?
        int best = -1;
        for (int i = 0; i < N; i++)
            if (p[i].arrival <= time && left[i] > 0 &&
                (best == -1 || left[i] < left[best]))
                best = i;

        if (best != running && best != -1)
            printf(" [%d] P%d", time, p[best].id);  // the CPU changes the process
        running = best;
        time++;
        if (best == -1)
            continue;               // nobody has arrived, the CPU is idle
        if (--left[best] == 0)
        {
            finish[best] = time;
            done++;
        }
    }
    printf(" [%d] end\n", time);

    float total_wait = 0, total_turn = 0;
    printf("Process  Arrival  Burst  Waiting  Turnaround\n");
    for (int i = 0; i < N; i++)
    {
        int turnaround = finish[i] - p[i].arrival;
        int waiting = turnaround - p[i].burst;
        total_wait += waiting;
        total_turn += turnaround;
        printf("P%-7d %-8d %-6d %-8d %d\n", p[i].id, p[i].arrival, p[i].burst,
               waiting, turnaround);
    }
    printf("Average waiting = %.2f, ", total_wait / N);
    printf("average turnaround = %.2f\n", total_turn / N);
    return 0;
}

/*
OUTPUT
------
Timeline: [0] P1 [1] P2 [5] P4 [10] P1 [17] P3 [26] end
Process  Arrival  Burst  Waiting  Turnaround
P1       0        8      9        17
P2       1        4      0        4
P3       2        9      15       24
P4       3        5      2        7
Average waiting = 6.50, average turnaround = 13.00
*/
