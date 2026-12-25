/*
 * Program : Best time to buy and sell a stock
 * Idea    : Remember the lowest price so far. For every day, check the profit if we sell on that day.
 * Time    : O(n)
 */

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int max_profit(const vector<int> &price)
{
    if (price.empty())
        return 0;
    int lowest = price[0], best = 0;
    for (int today : price)
    {
        best = max(best, today - lowest);   // sell today
        lowest = min(lowest, today);        // a better day to buy
    }
    return best;
}

int main()
{
    cout << "Prices 7 1 5 3 6 4: profit = " << max_profit({7, 1, 5, 3, 6, 4}) << endl;
    cout << "Prices 9 7 4 1: profit = " << max_profit({9, 7, 4, 1}) << endl;     // always falling, so do not buy
    return 0;
}

/*
OUTPUT
------
Prices 7 1 5 3 6 4: profit = 5
Prices 9 7 4 1: profit = 0
*/
