/*
 * Program : Travelling salesman problem
 * Idea    : Visit every city once and return home. A bit mask remembers which cities are visited.
 * Time    : O(n^2 x 2^n)
 */

#include <stdio.h>
#define N 4
#define INF 9999

int dist[N][N] = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
};
int memo[1 << N][N];                // saved answers (0 = not solved yet)
int next_city[1 << N][N];

// visited is a bit mask: 0101 means cities 0 and 2 are visited
int tsp(int visited, int city)
{
    if (visited == (1 << N) - 1)    // all bits are 1: go back home
        return dist[city][0];
    if (memo[visited][city])
        return memo[visited][city];

    int best = INF;
    for (int c = 0; c < N; c++)
        if (!(visited & (1 << c)))              // c is not visited yet
        {
            int cost = dist[city][c] + tsp(visited | (1 << c), c);
            if (cost < best)
            {
                best = cost;
                next_city[visited][city] = c;
            }
        }
    return memo[visited][city] = best;
}

int main()
{
    printf("Minimum cost = %d\n", tsp(1, 0));   // start at city 0

    printf("Path: 0");
    int visited = 1, city = 0;
    while (visited != (1 << N) - 1)
    {
        city = next_city[visited][city];
        visited |= 1 << city;
        printf(" -> %d", city);
    }
    printf(" -> 0\n");
    return 0;
}

/*
OUTPUT
------
Minimum cost = 80
Path: 0 -> 1 -> 3 -> 2 -> 0
*/
