/*
 * Program : 15 puzzle (branch and bound)
 * Idea    : cost = moves done + tiles in the wrong place. Always expand the state with the lowest cost.
 * Time    : exponential worst
 */

#include <stdio.h>
#include <string.h>
#define MAX 5000                    // enough for easy puzzles

struct State
{
    int tile[16];                   // 0 = empty space
    int blank, moves, cost, parent, open;
};

struct State s[MAX];
int count = 0;

int misplaced(int tile[])
{
    int wrong = 0;
    for (int i = 0; i < 15; i++)
        if (tile[i] != i + 1)
            wrong++;
    return wrong;
}

void print(int tile[])
{
    for (int i = 0; i < 16; i++)
    {
        if (tile[i]) printf("%3d", tile[i]);
        else         printf("  _");
        if (i % 4 == 3) printf("\n");
    }
    printf("\n");
}

void print_path(int i)
{
    if (i == -1) return;
    print_path(s[i].parent);        // parents first
    printf("Move %d\n", s[i].moves);
    print(s[i].tile);
}

int main()
{
    int start[16] = {1, 2, 3, 4,  5, 6, 0, 8,  9, 10, 7, 11,  13, 14, 15, 12};
    int row_step[] = {-1, 1, 0, 0}, col_step[] = {0, 0, -1, 1};

    memcpy(s[0].tile, start, sizeof(start));
    s[0].blank = 6;                 // index of 0
    s[0].parent = -1;
    s[0].cost = misplaced(start);
    s[0].open = 1;
    count = 1;

    while (1)
    {
        int best = -1;              // open state with the lowest cost
        for (int i = 0; i < count; i++)
            if (s[i].open && (best == -1 || s[i].cost < s[best].cost))
                best = i;
        if (best == -1 || count + 4 > MAX)
        {
            printf("No answer found within the limit\n");
            return 0;
        }
        s[best].open = 0;

        if (misplaced(s[best].tile) == 0)
        {
            print_path(best);
            printf("Solved in %d moves\n", s[best].moves);
            return 0;
        }

        int b = s[best].blank;
        for (int d = 0; d < 4; d++) // up, down, left, right
        {
            int r = b / 4 + row_step[d], c = b % 4 + col_step[d];
            if (r < 0 || r > 3 || c < 0 || c > 3)
                continue;
            int to = r * 4 + c;
            // do not go straight back to the previous state
            if (s[best].parent != -1 && s[s[best].parent].blank == to)
                continue;

            struct State *n = &s[count++];
            *n = s[best];
            n->tile[b] = n->tile[to];   // slide the tile into the space
            n->tile[to] = 0;
            n->blank = to;
            n->moves++;
            n->cost = n->moves + misplaced(n->tile);
            n->parent = best;
            n->open = 1;
        }
    }
}

/*
OUTPUT
------
Move 0
  1  2  3  4
  5  6  _  8
  9 10  7 11
 13 14 15 12

Move 1
  1  2  3  4
  5  6  7  8
  9 10  _ 11
 13 14 15 12

Move 2
  1  2  3  4
  5  6  7  8
  9 10 11  _
 13 14 15 12

Move 3
  1  2  3  4
  5  6  7  8
  9 10 11 12
 13 14 15  _

Solved in 3 moves
*/
