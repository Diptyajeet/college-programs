/*
 * Program : Word search in a grid (backtracking)
 * Idea    : From every cell, go in 4 directions. Mark a used cell, and unmark it when we come back.
 * Time    : O(cells * 3^length)
 */

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// i = the letter of the word that we need now
bool search_from(vector<string> &grid, int r, int c, const string &word, int i)
{
    int rows = grid.size(), cols = grid[0].size(), length = word.size();
    if (i == length)
        return true;                        // all letters found
    if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] != word[i])
        return false;

    grid[r][c] = '#';                       // do not use this cell twice
    bool found = search_from(grid, r + 1, c, word, i + 1) || search_from(grid, r - 1, c, word, i + 1)
              || search_from(grid, r, c + 1, word, i + 1) || search_from(grid, r, c - 1, word, i + 1);
    grid[r][c] = word[i];                   // backtrack
    return found;
}

bool exists(vector<string> &grid, const string &word)
{
    int rows = grid.size(), cols = grid[0].size();
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (search_from(grid, r, c, word, 0))       // try every cell as the start
                return true;
    return false;
}

int main()
{
    vector<string> grid = {"ABCE", "SFCS", "ADEE"};
    for (const string &row : grid)
        cout << row << endl;
    for (string word : {"ABCCED", "SEE", "ABCB"})       // ABCB needs the same B twice
        cout << word << ": " << (exists(grid, word) ? "found" : "not found") << endl;
    return 0;
}

/*
OUTPUT
------
ABCE
SFCS
ADEE
ABCCED: found
SEE: found
ABCB: not found
*/
