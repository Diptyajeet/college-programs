/*
 * Program : NLP: minimum edit distance (spell checking)
 * Idea    : Fewest inserts, deletes and replaces needed to turn one word into another.
 * Time    : O(n x m)
 */

#include <stdio.h>
#include <string.h>

int min3(int a, int b, int c)
{
    int m = a < b ? a : b;
    return m < c ? m : c;
}

// d[i][j] = changes needed for the first i letters of a and j letters of b
int edit_distance(const char *a, const char *b)
{
    int n = strlen(a), m = strlen(b), d[30][30];
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= m; j++)
        {
            if (i == 0)      d[i][j] = j;       // insert all letters
            else if (j == 0) d[i][j] = i;       // delete all letters
            else if (a[i - 1] == b[j - 1])
                d[i][j] = d[i - 1][j - 1];      // same letter: no cost
            else
                d[i][j] = 1 + min3(d[i - 1][j],         // delete
                                   d[i][j - 1],         // insert
                                   d[i - 1][j - 1]);    // replace
        }
    return d[n][m];
}

int main()
{
    const char *words[] = {"python", "program", "pointer"};
    const char *typed = "progam";
    int best = 0;

    for (int i = 0; i < 3; i++)
    {
        int distance = edit_distance(typed, words[i]);
        printf("%s -> %s = %d\n", typed, words[i], distance);
        if (distance < edit_distance(typed, words[best]))
            best = i;
    }
    printf("Did you mean: %s?\n", words[best]);
    return 0;
}

/*
OUTPUT
------
progam -> python = 5
progam -> program = 1
progam -> pointer = 6
Did you mean: program?
*/
