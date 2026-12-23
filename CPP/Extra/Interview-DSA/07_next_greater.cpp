/*
 * Program : Next greater element using a stack
 * Idea    : The stack keeps numbers still waiting for a bigger one.
 * Time    : O(n)
 */

#include <iostream>
#include <vector>
#include <stack>
using namespace std;

int main()
{
    vector<int> a = {4, 5, 2, 10, 8, 12};
    vector<int> answer(a.size(), -1);       // -1 until we find a bigger one
    stack<int> waiting;                     // indexes still waiting

    for (int i = 0; i < (int)a.size(); i++)
    {
        // a[i] is the answer for every smaller number on the stack
        while (!waiting.empty() && a[waiting.top()] < a[i])
        {
            answer[waiting.top()] = a[i];
            waiting.pop();
        }
        waiting.push(i);
    }

    for (size_t i = 0; i < a.size(); i++)
        cout << a[i] << " -> " << answer[i] << endl;
    cout << "(-1 means no greater element)" << endl;
    return 0;
}

/*
OUTPUT
------
4 -> 5
5 -> 10
2 -> 10
10 -> 12
8 -> 12
12 -> -1
(-1 means no greater element)
*/
