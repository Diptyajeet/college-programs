/*
 * Program : Word search in a grid (backtracking)
 * Idea    : From every cell, go in 4 directions. Mark a used cell, and unmark it when we come back.
 * Time    : O(cells * 3^length)
 */

#include <stdio.h>
#define ROWS 3
#define COLS 4

int search(char grid[ROWS][COLS + 1], int r, int c, const char *word)
{
    if (*word == '\0')
        return 1;                           // all letters found
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS || grid[r][c] != *word)
        return 0;

    char letter = grid[r][c];
    grid[r][c] = '#';                       // do not use this cell twice
    int found = search(grid, r + 1, c, word + 1) || search(grid, r - 1, c, word + 1)
             || search(grid, r, c + 1, word + 1) || search(grid, r, c - 1, word + 1);
    grid[r][c] = letter;                    // backtrack
    return found;
}

int exists(char grid[ROWS][COLS + 1], const char *word)
{
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (search(grid, r, c, word))   // try every cell as the start
                return 1;
    return 0;
}

int main()
{
    char grid[ROWS][COLS + 1] = {"ABCE", "SFCS", "ADEE"};
    const char *words[] = {"ABCCED", "SEE", "ABCB"};
    for (int i = 0; i < ROWS; i++)
        printf("%s\n", grid[i]);
    for (int i = 0; i < 3; i++)             // ABCB needs the same B twice
        printf("%s: %s\n", words[i], exists(grid, words[i]) ? "found" : "not found");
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
