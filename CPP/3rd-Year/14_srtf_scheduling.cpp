/*
 * Program : OS: SRTF (preemptive SJF) scheduling
 * Idea    : At every moment, run the process with the shortest REMAINING time. A new short process can stop a long one.
 * Time    : O(total time x n), with a heap O(total time x log n)
 */

#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

struct Process
{
    int id, arrival, burst;
};

int main()
{
    // sorted by arrival time
    vector<Process> p = {{1, 0, 8}, {2, 1, 4}, {3, 2, 9}, {4, 3, 5}};
    vector<int> finish(p.size());

    // (time still needed, index). greater: the smallest one is on top
    typedef pair<int, int> Item;
    priority_queue<Item, vector<Item>, greater<Item>> ready;
    size_t next = 0;                // next process that will arrive
    int time = 0, running = -1;

    cout << "Timeline:";
    while (next < p.size() || !ready.empty())
    {
        while (next < p.size() && p[next].arrival <= time)
        {
            ready.push({p[next].burst, (int)next});
            next++;
        }
        if (ready.empty())
        {
            time++;                 // nobody has arrived, the CPU is idle
            running = -1;
            continue;
        }
        Item now = ready.top();     // choose again at every moment
        ready.pop();
        if (now.second != running)
            cout << " [" << time << "] P" << p[now.second].id;
        running = now.second;
        time++;
        if (--now.first == 0)
            finish[now.second] = time;
        else
            ready.push(now);        // not finished, so it waits again
    }
    cout << " [" << time << "] end" << endl;

    double total_wait = 0, total_turn = 0;
    cout << "Process\tArrival\tBurst\tWaiting\tTurnaround" << endl;
    for (size_t i = 0; i < p.size(); i++)
    {
        int turnaround = finish[i] - p[i].arrival;
        int waiting = turnaround - p[i].burst;
        total_wait += waiting;
        total_turn += turnaround;
        cout << "P" << p[i].id << "\t" << p[i].arrival << "\t" << p[i].burst << "\t"
             << waiting << "\t" << turnaround << endl;
    }
    cout << fixed << setprecision(2);
    cout << "Average waiting = " << total_wait / p.size();
    cout << ", average turnaround = " << total_turn / p.size() << endl;
    return 0;
}

/*
OUTPUT
------
Timeline: [0] P1 [1] P2 [5] P4 [10] P1 [17] P3 [26] end
Process	Arrival	Burst	Waiting	Turnaround
P1	0	8	9	17
P2	1	4	0	4
P3	2	9	15	24
P4	3	5	2	7
Average waiting = 6.50, average turnaround = 13.00
*/
