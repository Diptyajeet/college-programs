/*
 * Program : 8 Queens problem (backtracking)
 * Idea    : Place one queen per row. If stuck, go back and move the previous queen.
 * Time    : O(n!) worst
 */

#include <stdio.h>
#include <stdlib.h>
#define N 8

int queen[N];                       // queen[row] = column of the queen
int solutions = 0;

int is_safe(int row, int col)
{
    for (int r = 0; r < row; r++)
        // same column, or same diagonal (row gap = column gap)
        if (queen[r] == col || abs(queen[r] - col) == row - r)
            return 0;
    return 1;
}

void print_board()
{
    for (int r = 0; r < N; r++)
    {
        for (int c = 0; c < N; c++)
            printf(queen[r] == c ? "Q " : ". ");
        printf("\n");
    }
}

void solve(int row)
{
    if (row == N)                   // all queens are placed
    {
        if (++solutions == 1)       // print only the first board
            print_board();
        return;
    }
    for (int col = 0; col < N; col++)
        if (is_safe(row, col))
        {
            queen[row] = col;
            solve(row + 1);         // coming back here = backtracking
        }
}

int main()
{
    solve(0);
    printf("Total solutions = %d\n", solutions);
    return 0;
}

/*
OUTPUT
------
Q . . . . . . .
. . . . Q . . .
. . . . . . . Q
. . . . . Q . .
. . Q . . . . .
. . . . . . Q .
. Q . . . . . .
. . . Q . . . .
Total solutions = 92
*/
