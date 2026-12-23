/*
 * Program : Job sequencing with deadlines
 * Idea    : Take the most profitable job first and give it the latest free slot before its deadline.
 * Time    : O(n^2)
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Job
{
    char name;
    int deadline, profit;
};

int main()
{
    vector<Job> jobs = {
        {'A', 2, 100}, {'B', 1, 19}, {'C', 2, 27}, {'D', 1, 25}, {'E', 3, 15}
    };
    // Highest profit first
    sort(jobs.begin(), jobs.end(),
         [](const Job &x, const Job &y) { return x.profit > y.profit; });

    vector<char> slot(jobs.size() + 1, '-');    // slot[1] = hour 1, '-' = free
    int total = 0;
    for (Job job : jobs)
        for (int t = job.deadline; t >= 1; t--) // latest slot first
            if (slot[t] == '-')
            {
                slot[t] = job.name;
                total += job.profit;
                break;
            }

    cout << "Order:";
    for (size_t t = 1; t < slot.size(); t++)
        if (slot[t] != '-')
            cout << " " << slot[t];
    cout << "\nTotal profit = " << total << endl;
    return 0;
}

/*
OUTPUT
------
Order: C A E
Total profit = 142
*/
