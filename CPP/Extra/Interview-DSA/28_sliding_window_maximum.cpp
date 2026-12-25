/*
 * Program : Maximum of every window using a deque
 * Idea    : Keep only the numbers that can still be a maximum. They go down, so the front is the biggest.
 * Time    : O(n)
 */

#include <deque>
#include <iostream>
#include <vector>
using namespace std;

vector<int> window_maximum(const vector<int> &a, int k)
{
    vector<int> answer;
    deque<int> q;                                   // positions, their values go down
    int n = a.size();
    if (k < 1)
        return answer;
    for (int i = 0; i < n; i++)
    {
        if (!q.empty() && q.front() <= i - k)
            q.pop_front();                          // this one left the window
        while (!q.empty() && a[q.back()] <= a[i])
            q.pop_back();                           // smaller and older: never useful again
        q.push_back(i);
        if (i >= k - 1)
            answer.push_back(a[q.front()]);         // the front is the biggest
    }
    return answer;
}

int main()
{
    cout << "Array: 1 3 -1 -3 5 3 6 7" << endl;
    cout << "Maximum of every 3:";
    for (int x : window_maximum({1, 3, -1, -3, 5, 3, 6, 7}, 3))
        cout << " " << x;
    cout << endl;
    return 0;
}

/*
OUTPUT
------
Array: 1 3 -1 -3 5 3 6 7
Maximum of every 3: 3 3 5 5 6 7
*/
