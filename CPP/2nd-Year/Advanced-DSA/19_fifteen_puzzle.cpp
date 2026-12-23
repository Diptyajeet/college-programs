/*
 * Program : 15 puzzle (branch and bound)
 * Idea    : cost = moves done + tiles in the wrong place. Always expand the state with the lowest cost.
 * Time    : exponential worst
 */

#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <set>
using namespace std;

typedef vector<int> Board;          // 16 numbers, 0 = empty space

struct State
{
    Board board;
    int moves, cost;
    vector<Board> path;             // boards seen on the way here
    // the queue must give the LOWEST cost first
    bool operator<(const State &other) const { return cost > other.cost; }
};

int misplaced(const Board &b)
{
    int wrong = 0;
    for (int i = 0; i < 15; i++)
        if (b[i] != i + 1)
            wrong++;
    return wrong;
}

void print(const Board &b)
{
    for (int i = 0; i < 16; i++)
    {
        if (b[i]) cout << setw(3) << b[i];
        else      cout << "  _";
        if (i % 4 == 3) cout << endl;
    }
    cout << endl;
}

int main()
{
    Board start = {1, 2, 3, 4,  5, 6, 0, 8,  9, 10, 7, 11,  13, 14, 15, 12};
    int row_step[] = {-1, 1, 0, 0}, col_step[] = {0, 0, -1, 1};

    priority_queue<State> open;
    set<Board> seen;                // never expand the same board twice
    open.push({start, 0, misplaced(start), {start}});

    while (!open.empty() && seen.size() < 50000)
    {
        State s = open.top();
        open.pop();
        if (!seen.insert(s.board).second)
            continue;               // already expanded

        if (misplaced(s.board) == 0)
        {
            for (size_t i = 0; i < s.path.size(); i++)
            {
                cout << "Move " << i << endl;
                print(s.path[i]);
            }
            cout << "Solved in " << s.moves << " moves" << endl;
            return 0;
        }

        int blank = 0;
        while (s.board[blank] != 0)
            blank++;
        for (int d = 0; d < 4; d++) // up, down, left, right
        {
            int r = blank / 4 + row_step[d], c = blank % 4 + col_step[d];
            if (r < 0 || r > 3 || c < 0 || c > 3)
                continue;
            State n = s;
            swap(n.board[blank], n.board[r * 4 + c]);   // slide a tile
            n.moves++;
            n.cost = n.moves + misplaced(n.board);
            n.path.push_back(n.board);
            open.push(n);
        }
    }
    cout << "No answer found within the limit" << endl;
    return 0;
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
