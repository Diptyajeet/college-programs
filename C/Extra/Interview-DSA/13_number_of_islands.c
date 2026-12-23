/*
 * Program : Number of islands (DFS on a grid)
 * Idea    : Find land, then visit all land joined to it. Each new start is a new island.
 * Time    : O(rows x columns)
 */

#include <stdio.h>
#define ROWS 4
#define COLS 5

int grid[ROWS][COLS] = {            // 1 = land, 0 = water
    {1, 1, 0, 0, 0},
    {1, 0, 0, 1, 1},
    {0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0}
};

void sink(int r, int c)
{
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS || grid[r][c] == 0)
        return;                     // outside, or water
    grid[r][c] = 0;                 // mark as visited
    sink(r - 1, c);
    sink(r + 1, c);
    sink(r, c - 1);
    sink(r, c + 1);
}

int main()
{
    int islands = 0;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (grid[r][c] == 1)
            {
                islands++;          // new land means a new island
                sink(r, c);
            }
    printf("Number of islands = %d\n", islands);
    return 0;
}

/*
OUTPUT
------
Number of islands = 3
*/
