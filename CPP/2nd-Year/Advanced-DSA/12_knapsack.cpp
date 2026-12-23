/*
 * Program : Knapsack: fractional (greedy) and 0/1 (DP)
 * Idea    : Fractional takes the best value per kg first. 0/1 must decide take or skip for each item.
 * Time    : greedy O(n log n), DP O(n x W)
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Item
{
    int value, weight;
};

// Greedy: best value per kg first
double fractional(vector<Item> items, int space)
{
    sort(items.begin(), items.end(), [](const Item &x, const Item &y) {
        return (double)x.value / x.weight > (double)y.value / y.weight;
    });
    double total = 0;
    for (Item it : items)
    {
        int take = min(it.weight, space);
        total += (double)it.value / it.weight * take;   // a part is allowed
        space -= take;
    }
    return total;
}

// best[i][w] = best value using the first i items and capacity w
int zero_one(const vector<Item> &items, int capacity)
{
    int n = items.size();
    vector<vector<int>> best(n + 1, vector<int>(capacity + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int w = 1; w <= capacity; w++)
        {
            best[i][w] = best[i - 1][w];                // skip the item
            int weight = items[i - 1].weight;
            if (weight <= w)                            // or take it
                best[i][w] = max(best[i][w],
                                 items[i - 1].value + best[i - 1][w - weight]);
        }
    return best[n][capacity];
}

int main()
{
    vector<Item> items = {{60, 10}, {100, 20}, {120, 30}};
    int capacity = 50;
    cout << "Capacity = " << capacity << endl;
    cout << "Fractional knapsack = " << fractional(items, capacity) << endl;
    cout << "0/1 knapsack = " << zero_one(items, capacity) << endl;
    return 0;
}

/*
OUTPUT
------
Capacity = 50
Fractional knapsack = 240
0/1 knapsack = 220
*/
