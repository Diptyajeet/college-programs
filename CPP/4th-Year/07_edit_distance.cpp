/*
 * Program : NLP: minimum edit distance (spell checking)
 * Idea    : Fewest inserts, deletes and replaces needed to turn one word into another.
 * Time    : O(n x m)
 */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// d[i][j] = changes needed for the first i letters of a and j letters of b
int edit_distance(const string &a, const string &b)
{
    int n = a.size(), m = b.size();
    vector<vector<int>> d(n + 1, vector<int>(m + 1));
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= m; j++)
        {
            if (i == 0)      d[i][j] = j;       // insert all letters
            else if (j == 0) d[i][j] = i;       // delete all letters
            else if (a[i - 1] == b[j - 1])
                d[i][j] = d[i - 1][j - 1];      // same letter: no cost
            else
                d[i][j] = 1 + min({d[i - 1][j],         // delete
                                   d[i][j - 1],         // insert
                                   d[i - 1][j - 1]});   // replace
        }
    return d[n][m];
}

int main()
{
    vector<string> words = {"python", "program", "pointer"};
    string typed = "progam", best = words[0];

    for (const string &word : words)
    {
        int distance = edit_distance(typed, word);
        cout << typed << " -> " << word << " = " << distance << endl;
        if (distance < edit_distance(typed, best))
            best = word;
    }
    cout << "Did you mean: " << best << "?" << endl;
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
