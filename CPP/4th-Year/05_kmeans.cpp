/*
 * Program : ML: K-means clustering
 * Idea    : Put each point in the nearest group, move the center to the group average, repeat.
 * Time    : O(n x k x rounds)
 */

#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
using namespace std;

int main()
{
    vector<double> data = {2, 4, 6, 20, 24, 28};
    double center[2] = {2, 4};      // first guess
    vector<double> group[2];

    for (int round = 1; round <= 10; round++)
    {
        group[0].clear();
        group[1].clear();
        for (double x : data)       // 1) join the nearest center
            group[fabs(x - center[0]) <= fabs(x - center[1]) ? 0 : 1].push_back(x);

        bool changed = false;
        for (int k = 0; k < 2; k++) // 2) move the center to the average
        {
            if (group[k].empty())
                continue;
            double sum = 0;
            for (double x : group[k])
                sum += x;
            double average = sum / group[k].size();
            if (fabs(average - center[k]) > 0.0001)
                changed = true;
            center[k] = average;
        }
        cout << fixed << setprecision(2);
        cout << "Round " << round << ": centers = " << center[0] << ", " << center[1] << endl;
        if (!changed)
            break;                  // centers stopped moving
    }

    cout << setprecision(0);
    for (int k = 0; k < 2; k++)
    {
        cout << "Group " << k + 1 << ":";
        for (double x : group[k])
            cout << " " << x;
        cout << endl;
    }
    return 0;
}

/*
OUTPUT
------
Round 1: centers = 2.00, 16.40
Round 2: centers = 4.00, 24.00
Round 3: centers = 4.00, 24.00
Group 1: 2 4 6
Group 2: 20 24 28
*/
