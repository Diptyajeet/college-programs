/*
 * Program : Travelling salesman problem
 * Idea    : Visit every city once and return home. A bit mask remembers which cities are visited.
 * Time    : O(n^2 x 2^n)
 */

#include <iostream>
#include <vector>
using namespace std;

const int N = 4, ALL = (1 << N) - 1;    // ALL = every bit is 1
vector<vector<int>> dist = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
};
int memo[1 << N][N];                    // saved answers (0 = not solved yet)
int next_city[1 << N][N];

// visited is a bit mask: 0101 means cities 0 and 2 are visited
int tsp(int visited, int city)
{
    if (visited == ALL)
        return dist[city][0];           // go back home
    if (memo[visited][city])
        return memo[visited][city];

    int best = 1e9;
    for (int c = 0; c < N; c++)
    {
        if (visited & (1 << c))
            continue;                   // already visited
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
    cout << "Minimum cost = " << tsp(1, 0) << endl;     // start at city 0

    cout << "Path: 0";
    int visited = 1, city = 0;
    while (visited != ALL)
    {
        city = next_city[visited][city];
        visited |= 1 << city;
        cout << " -> " << city;
    }
    cout << " -> 0" << endl;
    return 0;
}

/*
OUTPUT
------
Minimum cost = 80
Path: 0 -> 1 -> 3 -> 2 -> 0
*/
