/*
 * Program : House robber: biggest sum without neighbours (DP)
 * Idea    : For every house: rob it and add the best from 2 houses before, or skip it.
 * Time    : O(n), extra space O(1)
 */

#include <stdio.h>

int rob(int money[], int n)
{
    int before = 0, best = 0;               // best answer without and with the last house
    for (int i = 0; i < n; i++)
    {
        int take = before + money[i];       // rob it: the last house is not allowed
        before = best;
        if (take > best)
            best = take;                    // else skip this house
    }
    return best;
}

int main()
{
    int a[] = {2, 7, 9, 3, 1}, b[] = {5, 1, 1, 5};
    printf("Houses 2 7 9 3 1: best = %d\n", rob(a, 5));     // 2 + 9 + 1
    printf("Houses 5 1 1 5: best = %d\n", rob(b, 4));       // 5 + 5
    return 0;
}

/*
OUTPUT
------
Houses 2 7 9 3 1: best = 12
Houses 5 1 1 5: best = 10
*/
