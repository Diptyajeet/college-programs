/*
 * Program : Subsets and permutations (recursion)
 * Idea    : Subsets: take or skip each item. Permutations: try every item in every place.
 * Time    : O(2^n) and O(n!)
 */

#include <iostream>
#include <string>
using namespace std;

void subsets(const string &s, size_t i, string chosen)
{
    if (i == s.size())
    {
        cout << " {" << chosen << "}";
        return;
    }
    subsets(s, i + 1, chosen + s[i]);       // take it
    subsets(s, i + 1, chosen);              // skip it
}

// left = letters not used yet
void permutations(string left, string word)
{
    if (left.empty())
    {
        cout << " " << word;
        return;
    }
    for (size_t i = 0; i < left.size(); i++)
        permutations(left.substr(0, i) + left.substr(i + 1), word + left[i]);
}

int main()
{
    cout << "Subsets of abc:";
    subsets("abc", 0, "");
    cout << "\nPermutations of abc:";
    permutations("abc", "");
    cout << endl;
    // Ready-made: next_permutation in <algorithm>
    return 0;
}

/*
OUTPUT
------
Subsets of abc: {abc} {ab} {ac} {a} {bc} {b} {c} {}
Permutations of abc: abc acb bac bca cab cba
*/
