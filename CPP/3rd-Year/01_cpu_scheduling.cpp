/*
 * Program : OS: FCFS and SJF scheduling
 * Idea    : Turnaround = finish time - arrival (0 here), waiting = turnaround - burst. SJF runs the shortest job first.
 * Time    : FCFS O(n), SJF O(n log n) or O(n^2)
 */

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
using namespace std;

struct Process
{
    int id, burst;                  // burst = CPU time it needs
};

void schedule(string name, const vector<Process> &list)
{
    int time = 0;
    double total_wait = 0, total_turn = 0;

    cout << name << "\nProcess\tBurst\tWaiting\tTurnaround" << endl;
    for (Process p : list)
    {
        int waiting = time;         // it waited until now
        time += p.burst;            // now it runs completely
        total_wait += waiting;
        total_turn += time;
        cout << "P" << p.id << "\t" << p.burst << "\t" << waiting << "\t" << time << endl;
    }
    cout << fixed << setprecision(2);
    cout << "Average waiting = " << total_wait / list.size();
    cout << ", average turnaround = " << total_turn / list.size() << "\n" << endl;
}

int main()
{
    vector<Process> list = {{1, 6}, {2, 8}, {3, 7}, {4, 3}};
    schedule("FCFS (First Come First Served)", list);

    // SJF is FCFS after sorting by burst time
    sort(list.begin(), list.end(),
         [](const Process &a, const Process &b) { return a.burst < b.burst; });
    schedule("SJF (Shortest Job First)", list);
    return 0;
}

/*
OUTPUT
------
FCFS (First Come First Served)
Process	Burst	Waiting	Turnaround
P1	6	0	6
P2	8	6	14
P3	7	14	21
P4	3	21	24
Average waiting = 10.25, average turnaround = 16.25

SJF (Shortest Job First)
Process	Burst	Waiting	Turnaround
P4	3	0	3
P1	6	3	9
P3	7	9	16
P2	8	16	24
Average waiting = 7.00, average turnaround = 13.00
*/
