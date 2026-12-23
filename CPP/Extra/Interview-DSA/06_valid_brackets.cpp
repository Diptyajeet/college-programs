/*
 * Program : Valid brackets using a stack
 * Idea    : Push opening brackets. Each closing bracket must match the one on top.
 * Time    : O(n)
 */

#include <iostream>
#include <stack>
#include <string>
#include <map>
using namespace std;

bool is_valid(const string &s)
{
    map<char, char> pairs = {{')', '('}, {']', '['}, {'}', '{'}};
    stack<char> open;
    for (char ch : s)
    {
        if (!pairs.count(ch))       // not a closing one, so it opens
        {
            open.push(ch);
            continue;
        }
        if (open.empty() || open.top() != pairs[ch])
            return false;           // nothing to close, or wrong pair
        open.pop();
    }
    return open.empty();            // nothing may be left open
}

int main()
{
    for (string s : {"{[()]}", "([)]", "((", ")"})
        cout << s << " is " << (is_valid(s) ? "valid" : "not valid") << endl;
    return 0;
}

/*
OUTPUT
------
{[()]} is valid
([)] is not valid
(( is not valid
) is not valid
*/
