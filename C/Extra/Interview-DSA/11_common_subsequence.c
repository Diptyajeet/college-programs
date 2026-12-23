/*
 * Program : Longest common subsequence (DP)
 * Idea    : Same letter: take it (diagonal + 1). Different: best of skipping one letter.
 * Time    : O(n x m)
 */

#include <stdio.h>
#include <string.h>

int main()
{
    const char *a = "AGGTAB", *b = "GXTXAYB";
    int n = strlen(a), m = strlen(b);
    int d[20][20] = {{0}};          // d[i][j] = answer for first i and j letters
    char result[20];

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
        {
            if (a[i - 1] == b[j - 1])
                d[i][j] = d[i - 1][j - 1] + 1;
            else
                d[i][j] = d[i - 1][j] > d[i][j - 1] ? d[i - 1][j] : d[i][j - 1];
        }

    // Walk back from the last cell to collect the letters
    int i = n, j = m, k = d[n][m];
    result[k] = '\0';
    while (i > 0 && j > 0)
    {
        if (a[i - 1] == b[j - 1])
        {
            result[--k] = a[i - 1];
            i--;
            j--;
        }
        else if (d[i - 1][j] >= d[i][j - 1])
            i--;
        else
            j--;
    }
    printf("Words: %s and %s\n", a, b);
    printf("Longest common subsequence = %s\nLength = %d\n", result, d[n][m]);
    return 0;
}

/*
OUTPUT
------
Words: AGGTAB and GXTXAYB
Longest common subsequence = GTAB
Length = 4
*/
