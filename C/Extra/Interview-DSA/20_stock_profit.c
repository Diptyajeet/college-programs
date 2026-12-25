/*
 * Program : Best time to buy and sell a stock
 * Idea    : Remember the lowest price so far. For every day, check the profit if we sell on that day.
 * Time    : O(n)
 */

#include <stdio.h>

int max_profit(int price[], int n)
{
    int best = 0;
    if (n == 0)
        return 0;
    int lowest = price[0];
    for (int i = 1; i < n; i++)
    {
        if (price[i] - lowest > best)
            best = price[i] - lowest;       // sell today
        if (price[i] < lowest)
            lowest = price[i];              // a better day to buy
    }
    return best;
}

int main()
{
    int a[] = {7, 1, 5, 3, 6, 4}, b[] = {9, 7, 4, 1};
    printf("Prices 7 1 5 3 6 4: profit = %d\n", max_profit(a, 6));
    printf("Prices 9 7 4 1: profit = %d\n", max_profit(b, 4));     // always falling, so do not buy
    return 0;
}

/*
OUTPUT
------
Prices 7 1 5 3 6 4: profit = 5
Prices 9 7 4 1: profit = 0
*/
