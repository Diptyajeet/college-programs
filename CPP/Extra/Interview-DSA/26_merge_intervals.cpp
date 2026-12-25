/*
 * Program : Merge overlapping intervals
 * Idea    : Sort by start. If the next one starts before the last one ends, join them.
 * Time    : O(n log n)
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

typedef vector<pair<int, int>> Intervals;           // first = start, second = end

Intervals merge_intervals(Intervals a)
{
    Intervals result;
    sort(a.begin(), a.end());                       // sort by start
    for (const auto &x : a)
    {
        if (!result.empty() && x.first <= result.back().second)
            result.back().second = max(result.back().second, x.second);     // overlap: make it longer
        else
            result.push_back(x);                    // gap: start a new one
    }
    return result;
}

void print_intervals(const string &name, const Intervals &a)
{
    cout << name << ":";
    for (const auto &x : a)
        cout << " [" << x.first << "," << x.second << "]";
    cout << endl;
}

int main()
{
    Intervals a = {{8, 10}, {1, 3}, {2, 6}, {15, 18}, {17, 20}, {4, 5}};
    print_intervals("Intervals", a);
    print_intervals("Merged", merge_intervals(a));
    return 0;
}

/*
OUTPUT
------
Intervals: [8,10] [1,3] [2,6] [15,18] [17,20] [4,5]
Merged: [1,6] [8,10] [15,20]
*/
