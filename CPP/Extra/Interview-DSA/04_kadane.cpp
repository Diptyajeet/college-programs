/*
 * Program : Maximum subarray sum (Kadane)
 * Idea    : At each number: continue the old sum, or start fresh from here? Take the bigger one.
 * Time    : O(n)
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int current = a[0], best = a[0];
    int start = 0, best_start = 0, best_end = 0;

    for (int i = 1; i < (int)a.size(); i++)
    {
        if (current < 0)            // a negative sum only hurts: start fresh
        {
            current = a[i];
            start = i;
        }
        else
            current += a[i];

        if (current > best)
        {
            best = current;
            best_start = start;
            best_end = i;
        }
    }
    cout << "Maximum sum = " << best << "\nSubarray:";
    for (int i = best_start; i <= best_end; i++)
        cout << " " << a[i];
    cout << endl;
    return 0;
}

/*
OUTPUT
------
Maximum sum = 6
Subarray: 4 -1 2 1
*/
