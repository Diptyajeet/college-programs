/*
 * Program : 8 Queens problem (backtracking)
 * Idea    : Place one queen per row. If stuck, go back and move the previous queen.
 * Time    : O(n!) worst
 */

#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

class NQueens
{
    int n, solutions = 0;
    vector<int> queen;              // queen[row] = column of the queen

    bool is_safe(int row, int col)
    {
        for (int r = 0; r < row; r++)
            // same column, or same diagonal (row gap = column gap)
            if (queen[r] == col || abs(queen[r] - col) == row - r)
                return false;
        return true;
    }

    void print_board()
    {
        for (int col : queen)
        {
            for (int c = 0; c < n; c++)
                cout << (c == col ? "Q " : ". ");
            cout << endl;
        }
    }

public:
    NQueens(int size) : n(size), queen(size) {}

    void solve(int row = 0)
    {
        if (row == n)               // all queens are placed
        {
            if (++solutions == 1)   // print only the first board
                print_board();
            return;
        }
        for (int col = 0; col < n; col++)
            if (is_safe(row, col))
            {
                queen[row] = col;
                solve(row + 1);     // coming back here = backtracking
            }
    }

    int count() { return solutions; }
};

int main()
{
    NQueens board(8);
    board.solve();
    cout << "Total solutions = " << board.count() << endl;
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
