/*
 * Program : Number of islands (DFS on a grid)
 * Idea    : Find land, then visit all land joined to it. Each new start is a new island.
 * Time    : O(rows x columns)
 */

#include <iostream>
#include <vector>
using namespace std;

typedef vector<vector<int>> Grid;

void sink(Grid &g, int r, int c)
{
    if (r < 0 || r >= (int)g.size() || c < 0 || c >= (int)g[0].size() || g[r][c] == 0)
        return;                     // outside, or water
    g[r][c] = 0;                    // mark as visited
    sink(g, r - 1, c);
    sink(g, r + 1, c);
    sink(g, r, c - 1);
    sink(g, r, c + 1);
}

int count_islands(Grid g)           // a copy, so the original grid is safe
{
    int islands = 0;
    for (size_t r = 0; r < g.size(); r++)
        for (size_t c = 0; c < g[0].size(); c++)
            if (g[r][c] == 1)
            {
                islands++;          // new land means a new island
                sink(g, r, c);
            }
    return islands;
}

int main()
{
    Grid grid = {                   // 1 = land, 0 = water
        {1, 1, 0, 0, 0},
        {1, 0, 0, 1, 1},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0}
    };
    cout << "Number of islands = " << count_islands(grid) << endl;
    return 0;
}

/*
OUTPUT
------
Number of islands = 3
*/
