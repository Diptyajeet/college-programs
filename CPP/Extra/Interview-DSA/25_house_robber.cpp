/*
 * Program : House robber: biggest sum without neighbours (DP)
 * Idea    : For every house: rob it and add the best from 2 houses before, or skip it.
 * Time    : O(n), extra space O(1)
 */

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int rob(const vector<int> &money)
{
    int before = 0, best = 0;               // best answer without and with the last house
    for (int x : money)
    {
        int take = before + x;              // rob it: the last house is not allowed
        before = best;
        best = max(best, take);             // or skip this house
    }
    return best;
}

int main()
{
    cout << "Houses 2 7 9 3 1: best = " << rob({2, 7, 9, 3, 1}) << endl;    // 2 + 9 + 1
    cout << "Houses 5 1 1 5: best = " << rob({5, 1, 1, 5}) << endl;         // 5 + 5
    return 0;
}

/*
OUTPUT
------
Houses 2 7 9 3 1: best = 12
Houses 5 1 1 5: best = 10
*/
