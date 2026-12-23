/*
 * Program : OS: Banker's algorithm (deadlock avoidance)
 * Idea    : Find an order in which every process can finish with the available resources.
 * Time    : O(n^2 x m)
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    typedef vector<vector<int>> Table;      // row = process, column = resource
    Table allocated = {{0,1,0}, {2,0,0}, {3,0,2}, {2,1,1}, {0,0,2}};
    Table maximum   = {{7,5,3}, {3,2,2}, {9,0,2}, {2,2,2}, {4,3,3}};
    vector<int> available = {3, 3, 2}, order;
    size_t n = allocated.size(), m = available.size();
    vector<bool> finished(n, false);

    bool progress = true;
    while (progress)
    {
        progress = false;
        for (size_t i = 0; i < n; i++)
        {
            if (finished[i])
                continue;
            bool can_run = true;
            for (size_t j = 0; j < m; j++)  // need = maximum - allocated
                if (maximum[i][j] - allocated[i][j] > available[j])
                    can_run = false;

            if (can_run)
            {
                for (size_t j = 0; j < m; j++)
                    available[j] += allocated[i][j];    // it returns everything
                finished[i] = true;
                order.push_back(i);
                progress = true;
            }
        }
    }

    if (order.size() < n)
    {
        cout << "System is NOT safe (deadlock possible)" << endl;
        return 0;
    }
    cout << "System is safe\nSafe order:";
    for (int p : order)
        cout << " P" << p;
    cout << endl;
    return 0;
}

/*
OUTPUT
------
System is safe
Safe order: P1 P3 P4 P0 P2
*/
