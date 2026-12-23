/*
 * Program : OS: Priority scheduling
 * Idea    : The CPU always takes the most important process first. Here a smaller number = more important.
 * Time    : O(n log n) or O(n^2)
 */

#include <stdio.h>
#define N 5

struct Process
{
    int id, burst, priority;        // smaller number = more important
};

int main()
{
    struct Process p[N] = {{1, 10, 3}, {2, 1, 1}, {3, 2, 4}, {4, 1, 5}, {5, 5, 2}};

    // Sort by priority. Equal priorities keep their order (first come first served)
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - 1 - i; j++)
            if (p[j].priority > p[j + 1].priority)
            {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }

    int time = 0;
    float total_wait = 0, total_turn = 0;
    printf("Process  Priority  Burst  Waiting  Turnaround\n");
    for (int i = 0; i < N; i++)
    {
        int waiting = time;
        time += p[i].burst;
        total_wait += waiting;
        total_turn += time;
        printf("P%-7d %-9d %-6d %-8d %d\n", p[i].id, p[i].priority, p[i].burst, waiting, time);
    }
    printf("Average waiting = %.2f, ", total_wait / N);
    printf("average turnaround = %.2f\n", total_turn / N);

    // Problem: starvation. If important processes keep coming, P4 never runs.
    // Solution: aging. Raise the priority of a process that waits for long.
    return 0;
}

/*
OUTPUT
------
Process  Priority  Burst  Waiting  Turnaround
P2       1         1      0        1
P5       2         5      1        6
P1       3         10     6        16
P3       4         2      16       18
P4       5         1      18       19
Average waiting = 8.20, average turnaround = 12.00
*/
