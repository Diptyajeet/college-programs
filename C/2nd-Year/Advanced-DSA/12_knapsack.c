/*
 * Program : Knapsack: fractional (greedy) and 0/1 (DP)
 * Idea    : Fractional takes the best value per kg first. 0/1 must decide take or skip for each item.
 * Time    : greedy O(n log n), DP O(n x W)
 */

#include <stdio.h>
#define N 3
#define W 50                        // bag capacity in kg

int max(int a, int b)
{
    return a > b ? a : b;
}

// Greedy: items are already in order of value per kg (6, 5, 4)
float fractional(int value[], int weight[])
{
    float total = 0;
    int space = W;
    for (int i = 0; i < N && space > 0; i++)
    {
        int take = weight[i] < space ? weight[i] : space;
        total += (float)value[i] / weight[i] * take;    // a part is allowed
        space -= take;
    }
    return total;
}

// best[i][w] = best value using the first i items and capacity w
int zero_one(int value[], int weight[])
{
    int best[N + 1][W + 1];
    for (int i = 0; i <= N; i++)
        for (int w = 0; w <= W; w++)
        {
            if (i == 0 || w == 0)
                best[i][w] = 0;
            else if (weight[i - 1] > w)
                best[i][w] = best[i - 1][w];            // too heavy, skip
            else
                best[i][w] = max(best[i - 1][w],        // skip or take
                    value[i - 1] + best[i - 1][w - weight[i - 1]]);
        }
    return best[N][W];
}

int main()
{
    int value[N] = {60, 100, 120};
    int weight[N] = {10, 20, 30};
    printf("Capacity = %d\n", W);
    printf("Fractional knapsack = %.2f\n", fractional(value, weight));
    printf("0/1 knapsack = %d\n", zero_one(value, weight));
    return 0;
}

/*
OUTPUT
------
Capacity = 50
Fractional knapsack = 240.00
0/1 knapsack = 220
*/
