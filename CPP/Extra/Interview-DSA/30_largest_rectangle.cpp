/*
 * Program : Largest rectangle in a histogram using a stack
 * Idea    : A bar can grow until a shorter bar on each side. A stack of rising bars finds both sides.
 * Time    : O(n)
 */

#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>
using namespace std;

int largest_rectangle(const vector<int> &height)
{
    stack<int> s;                                   // positions, their heights go up
    int best = 0, n = height.size();
    for (int i = 0; i <= n; i++)
    {
        int now = i < n ? height[i] : 0;            // height 0 at the end empties the stack
        while (!s.empty() && height[s.top()] >= now)
        {
            int h = height[s.top()];                // this bar cannot go further right
            s.pop();
            int left = s.empty() ? -1 : s.top();    // the first shorter bar on the left
            best = max(best, h * (i - left - 1));
        }
        s.push(i);
    }
    return best;
}

int main()
{
    cout << "Bars 2 1 5 6 2 3: area = " << largest_rectangle({2, 1, 5, 6, 2, 3}) << endl;   // 5 and 6, width 2
    cout << "Bars 2 2 2: area = " << largest_rectangle({2, 2, 2}) << endl;
    return 0;
}

/*
OUTPUT
------
Bars 2 1 5 6 2 3: area = 10
Bars 2 2 2: area = 6
*/
