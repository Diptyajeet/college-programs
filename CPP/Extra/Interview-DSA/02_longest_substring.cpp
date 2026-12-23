/*
 * Program : Sliding window: longest substring without repeating letters
 * Idea    : Grow the window to the right. When a letter repeats, move the left side past its last place.
 * Time    : O(n)
 */

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

int main()
{
    string text = "abcabcbb", best;
    unordered_map<char, int> last;  // last index of every character
    int start = 0;

    for (int i = 0; i < (int)text.size(); i++)
    {
        char ch = text[i];
        if (last.count(ch) && last[ch] >= start)
            start = last[ch] + 1;   // jump past the repeated letter
        last[ch] = i;

        if (i - start + 1 > (int)best.size())
            best = text.substr(start, i - start + 1);
    }
    cout << "Text: " << text << endl;
    cout << "Longest: " << best << ", length = " << best.size() << endl;
    return 0;
}

/*
OUTPUT
------
Text: abcabcbb
Longest: abc, length = 3
*/
