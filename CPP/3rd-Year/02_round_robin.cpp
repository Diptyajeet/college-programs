/*
 * Program : OS: Round Robin scheduling
 * Idea    : Every process gets a small time slice (quantum) in turn.
 * Time    : O(total burst / quantum)
 */

#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
using namespace std;

int main()
{
    vector<int> burst = {24, 3, 3}, left = burst, finish(3);
    int quantum = 4, time = 0;

    queue<int> ready;               // processes waiting for the CPU
    for (int i = 0; i < 3; i++)
        ready.push(i);

    cout << "Gantt chart: 0";
    while (!ready.empty())
    {
        int i = ready.front();
        ready.pop();
        int run = min(left[i], quantum);
        time += run;
        left[i] -= run;
        cout << " [P" << i + 1 << "] " << time;
        if (left[i] > 0)
            ready.push(i);          // not finished: go to the back of the queue
        else
            finish[i] = time;
    }

    double total = 0;
    cout << "\n\nProcess\tBurst\tWaiting\tTurnaround" << endl;
    for (int i = 0; i < 3; i++)
    {
        int waiting = finish[i] - burst[i];
        total += waiting;
        cout << "P" << i + 1 << "\t" << burst[i] << "\t" << waiting << "\t" << finish[i] << endl;
    }
    cout << "Average waiting = " << fixed << setprecision(2) << total / 3 << endl;
    return 0;
}

/*
OUTPUT
------
Gantt chart: 0 [P1] 4 [P2] 7 [P3] 10 [P1] 14 [P1] 18 [P1] 22 [P1] 26 [P1] 30

Process	Burst	Waiting	Turnaround
P1	24	6	30
P2	3	4	7
P3	3	7	10
Average waiting = 5.67
*/
