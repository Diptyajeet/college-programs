/*
 * Program : OS: Round Robin scheduling
 * Idea    : Every process gets a small time slice (quantum) in turn.
 * Time    : O(total burst / quantum)
 */

#include <stdio.h>
#define N 3

int main()
{
    int burst[N] = {24, 3, 3}, left[N], finish[N];
    int quantum = 4, time = 0, done = 0;

    for (int i = 0; i < N; i++)
        left[i] = burst[i];         // time still needed

    printf("Gantt chart: 0");
    while (done < N)
        for (int i = 0; i < N; i++)
        {
            if (left[i] == 0)
                continue;           // already finished
            int run = left[i] < quantum ? left[i] : quantum;
            time += run;
            left[i] -= run;
            printf(" [P%d] %d", i + 1, time);
            if (left[i] == 0)
            {
                finish[i] = time;
                done++;
            }
        }

    float total = 0;
    printf("\n\nProcess  Burst  Waiting  Turnaround\n");
    for (int i = 0; i < N; i++)
    {
        int waiting = finish[i] - burst[i];
        total += waiting;
        printf("P%-7d %-6d %-8d %d\n", i + 1, burst[i], waiting, finish[i]);
    }
    printf("Average waiting = %.2f\n", total / N);
    return 0;
}

/*
OUTPUT
------
Gantt chart: 0 [P1] 4 [P2] 7 [P3] 10 [P1] 14 [P1] 18 [P1] 22 [P1] 26 [P1] 30

Process  Burst  Waiting  Turnaround
P1       24     6        30
P2       3      4        7
P3       3      7        10
Average waiting = 5.67
*/
