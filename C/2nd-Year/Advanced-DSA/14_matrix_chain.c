/*
 * Program : Matrix chain multiplication
 * Idea    : Try every place to split the chain and keep the cheapest (dynamic programming).
 * Time    : O(n^3)
 */

#include <stdio.h>
#define N 4                         // number of matrices

int split[N + 1][N + 1];            // where the best cut is

void print_order(int i, int j)
{
    if (i == j)
    {
        printf("A%d", i);
        return;
    }
    printf("(");
    print_order(i, split[i][j]);
    print_order(split[i][j] + 1, j);
    printf(")");
}

int main()
{
    // A1 = 40x20, A2 = 20x30, A3 = 30x10, A4 = 10x30
    int p[N + 1] = {40, 20, 30, 10, 30};
    int cost[N + 1][N + 1] = {{0}};

    for (int len = 2; len <= N; len++)          // short chains first
        for (int i = 1; i + len - 1 <= N; i++)
        {
            int j = i + len - 1;
            cost[i][j] = -1;
            for (int k = i; k < j; k++)         // try every cut
            {
                int c = cost[i][k] + cost[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (cost[i][j] == -1 || c < cost[i][j])
                {
                    cost[i][j] = c;
                    split[i][j] = k;
                }
            }
        }

    printf("Minimum multiplications = %d\n", cost[1][N]);
    printf("Best order = ");
    print_order(1, N);
    printf("\n");
    return 0;
}

/*
OUTPUT
------
Minimum multiplications = 26000
Best order = ((A1(A2A3))A4)
*/
