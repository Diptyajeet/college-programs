/*
 * Program : Coin change: fewest coins (DP)
 * Idea    : Best for an amount = 1 + best for (amount - coin). Try every coin.
 * Time    : O(amount x coins)
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> coins = {1, 5, 6};
    const int amount = 11, INF = 1e9;               // INF = not possible
    vector<int> best(amount + 1, INF), last(amount + 1, 0);

    best[0] = 0;                                    // amount 0 needs 0 coins
    for (int x = 1; x <= amount; x++)
        for (int coin : coins)
            if (coin <= x && best[x - coin] + 1 < best[x])
            {
                best[x] = best[x - coin] + 1;
                last[x] = coin;                     // coin used at the end
            }

    cout << "Coins: 1 5 6, Amount: " << amount << endl;
    if (best[amount] >= INF)
    {
        cout << "Not possible" << endl;
        return 0;
    }
    cout << "Fewest coins = " << best[amount] << "\nUsed:";
    for (int x = amount; x > 0; x -= last[x])       // walk back to 0
        cout << " " << last[x];
    cout << endl;
    return 0;
}

/*
OUTPUT
------
Coins: 1 5 6, Amount: 11
Fewest coins = 2
Used: 5 6
*/
