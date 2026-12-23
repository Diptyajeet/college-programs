/*
 * Program : OS: Priority scheduling
 * Idea    : The CPU always takes the most important process first. Here a smaller number = more important.
 * Time    : O(n log n) or O(n^2)
 */

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
using namespace std;

struct Process
{
    int id, burst, priority;        // smaller number = more important
};

int main()
{
    vector<Process> list = {{1, 10, 3}, {2, 1, 1}, {3, 2, 4}, {4, 1, 5}, {5, 5, 2}};

    // stable_sort: equal priorities keep their order (first come first served)
    stable_sort(list.begin(), list.end(),
                [](const Process &a, const Process &b) { return a.priority < b.priority; });

    int time = 0;
    double total_wait = 0, total_turn = 0;
    cout << "Process\tPriority\tBurst\tWaiting\tTurnaround" << endl;
    for (const Process &p : list)
    {
        int waiting = time;
        time += p.burst;
        total_wait += waiting;
        total_turn += time;
        cout << "P" << p.id << "\t" << p.priority << "\t\t" << p.burst << "\t"
             << waiting << "\t" << time << endl;
    }
    cout << fixed << setprecision(2);
    cout << "Average waiting = " << total_wait / list.size();
    cout << ", average turnaround = " << total_turn / list.size() << endl;

    // Problem: starvation. If important processes keep coming, P4 never runs.
    // Solution: aging. Raise the priority of a process that waits for long.
    return 0;
}

/*
OUTPUT
------
Process	Priority	Burst	Waiting	Turnaround
P2	1		1	0	1
P5	2		5	1	6
P1	3		10	6	16
P3	4		2	16	18
P4	5		1	18	19
Average waiting = 8.20, average turnaround = 12.00
*/
