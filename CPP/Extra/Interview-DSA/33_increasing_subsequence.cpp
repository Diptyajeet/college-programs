/*
 * Program : Longest increasing subsequence using binary search
 * Idea    : For every length, keep the smallest last number. Binary search finds where a new number goes.
 * Time    : O(n log n)
 */

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int longest_increasing(const vector<int> &a)
{
    vector<int> tail;                           // tail[i] = smallest end of a sequence of length i + 1
    for (int x : a)
    {
        // tail is sorted, so binary search finds the first end that is not smaller than x
        auto place = lower_bound(tail.begin(), tail.end(), x);
        if (place == tail.end())
            tail.push_back(x);                  // it goes after all the ends: longer sequence
        else
            *place = x;                         // a smaller end is easier to continue
    }
    return tail.size();
}

int main()
{
    cout << "10 9 2 5 3 7 101 18: length = " << longest_increasing({10, 9, 2, 5, 3, 7, 101, 18}) << endl;   // 2 3 7 18
    cout << "4 4 4: length = " << longest_increasing({4, 4, 4}) << endl;     // equal is not increasing
    return 0;
}

/*
OUTPUT
------
10 9 2 5 3 7 101 18: length = 4
4 4 4: length = 1
*/
