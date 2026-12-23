/*
 * Program : KMP string matching
 * Idea    : When letters do not match, use what we already know about the pattern, and never go back in the text.
 * Time    : O(n + m)
 */

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// lps[i] = length of the longest start of the pattern that is also
// the end of pattern[0..i]. Example: ABAB -> 0 0 1 2
vector<int> build_lps(const string &pattern)
{
    vector<int> lps(pattern.size(), 0);
    int len = 0;
    for (size_t i = 1; i < pattern.size(); i++)
    {
        while (len > 0 && pattern[i] != pattern[len])
            len = lps[len - 1];     // try a shorter start
        if (pattern[i] == pattern[len])
            len++;
        lps[i] = len;
    }
    return lps;
}

// Returns all start positions
vector<int> kmp(const string &text, const string &pattern)
{
    vector<int> found;
    if (pattern.empty())
        return found;
    vector<int> lps = build_lps(pattern);
    int m = pattern.size(), matched = 0;

    for (int i = 0; i < (int)text.size(); i++)  // i never goes back
    {
        while (matched > 0 && text[i] != pattern[matched])
            matched = lps[matched - 1];         // keep the part that still fits
        if (text[i] == pattern[matched])
            matched++;
        if (matched == m)
        {
            found.push_back(i - m + 1);
            matched = lps[matched - 1];         // look for the next one
        }
    }
    return found;
}

int main()
{
    string text = "ABABABCABAB", pattern = "ABAB";
    cout << "Text: " << text << ", Pattern: " << pattern << endl;
    cout << "LPS table:";
    for (int x : build_lps(pattern))
        cout << " " << x;
    cout << "\nFound at index:";
    for (int position : kmp(text, pattern))
        cout << " " << position;
    cout << endl;
    return 0;
}

/*
OUTPUT
------
Text: ABABABCABAB, Pattern: ABAB
LPS table: 0 0 1 2
Found at index: 0 2 7
*/
