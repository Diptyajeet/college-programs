/*
 * Program : Coin change: fewest coins (DP)
 * Idea    : Best for an amount = 1 + best for (amount - coin). Try every coin.
 * Time    : O(amount x coins)
 */

#include <stdio.h>
#define AMOUNT 11
#define INF 9999                    // means "not possible"

int main()
{
    int coins[] = {1, 5, 6}, n = 3;
    int best[AMOUNT + 1], last[AMOUNT + 1];     // last = coin used at the end

    best[0] = 0;                    // amount 0 needs 0 coins
    for (int x = 1; x <= AMOUNT; x++)
    {
        best[x] = INF;
        for (int i = 0; i < n; i++)
            if (coins[i] <= x && best[x - coins[i]] + 1 < best[x])
            {
                best[x] = best[x - coins[i]] + 1;
                last[x] = coins[i];
            }
    }

    printf("Coins: 1 5 6, Amount: %d\n", AMOUNT);
    if (best[AMOUNT] >= INF)
    {
        printf("Not possible\n");
        return 0;
    }
    printf("Fewest coins = %d\nUsed:", best[AMOUNT]);
    for (int x = AMOUNT; x > 0; x -= last[x])   // walk back to 0
        printf(" %d", last[x]);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Coins: 1 5 6, Amount: 11
Fewest coins = 2
Used: 5 6
*/
