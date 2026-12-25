/*
 * Program : Check if two words are anagrams
 * Idea    : Same letters, same count. Add 1 for the first word, take 1 away for the second. All must be 0.
 * Time    : O(n)
 */

#include <iostream>
#include <string>
using namespace std;

bool is_anagram(const string &s, const string &t)
{
    int count[256] = {0};
    for (unsigned char c : s)
        count[c]++;                         // letters of s add 1
    for (unsigned char c : t)
        count[c]--;                         // letters of t take 1 away

    for (int x : count)
        if (x != 0)                         // one word has more of this letter
            return false;
    return true;
}

int main()
{
    cout << "listen, silent: " << (is_anagram("listen", "silent") ? "anagram" : "not anagram") << endl;
    cout << "hello, world: " << (is_anagram("hello", "world") ? "anagram" : "not anagram") << endl;
    cout << "aab, abb: " << (is_anagram("aab", "abb") ? "anagram" : "not anagram") << endl;
    // Short way: sort both words and compare them, O(n log n)
    return 0;
}

/*
OUTPUT
------
listen, silent: anagram
hello, world: not anagram
aab, abb: not anagram
*/
