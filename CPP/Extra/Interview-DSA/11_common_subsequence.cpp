/*
 * Program : Longest common subsequence (DP)
 * Idea    : Same letter: take it (diagonal + 1). Different: best of skipping one letter.
 * Time    : O(n x m)
 */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    string a = "AGGTAB", b = "GXTXAYB", result;
    int n = a.size(), m = b.size();
    // d[i][j] = answer for the first i letters of a and j letters of b
    vector<vector<int>> d(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            d[i][j] = a[i - 1] == b[j - 1] ? d[i - 1][j - 1] + 1
                                           : max(d[i - 1][j], d[i][j - 1]);

    // Walk back from the last cell to collect the letters
    int i = n, j = m;
    while (i > 0 && j > 0)
    {
        if (a[i - 1] == b[j - 1])
        {
            result += a[i - 1];
            i--;
            j--;
        }
        else if (d[i - 1][j] >= d[i][j - 1])
            i--;
        else
            j--;
    }
    reverse(result.begin(), result.end());      // we collected from the end

    cout << "Words: " << a << " and " << b << endl;
    cout << "Longest common subsequence = " << result << endl;
    cout << "Length = " << d[n][m] << endl;
    return 0;
}

/*
OUTPUT
------
Words: AGGTAB and GXTXAYB
Longest common subsequence = GTAB
Length = 4
*/
