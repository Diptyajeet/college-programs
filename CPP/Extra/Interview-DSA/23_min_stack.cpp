/*
 * Program : Stack that also gives the minimum
 * Idea    : With every number, also save the smallest number at that moment.
 * Time    : O(1) for every operation
 */

#include <algorithm>
#include <iostream>
#include <stack>
using namespace std;

class MinStack
{
    stack<int> data, minimum;       // top of minimum = smallest number in the stack

public:
    void push(int x)
    {
        minimum.push(minimum.empty() ? x : min(x, minimum.top()));
        data.push(x);
    }

    bool pop()
    {
        if (data.empty())
            return false;
        data.pop();
        minimum.pop();              // the old minimum comes back by itself
        return true;
    }

    // Use these two only when the stack is not empty
    int top() const { return data.top(); }
    int get_min() const { return minimum.top(); }
};

int main()
{
    MinStack s;
    for (int x : {5, 3, 8, 2})
    {
        s.push(x);
        cout << "Push " << x << ": minimum = " << s.get_min() << endl;
    }
    for (int i = 0; i < 3; i++)
    {
        s.pop();
        cout << "Pop: top = " << s.top() << ", minimum = " << s.get_min() << endl;
    }
    return 0;
}

/*
OUTPUT
------
Push 5: minimum = 5
Push 3: minimum = 3
Push 8: minimum = 3
Push 2: minimum = 2
Pop: top = 8, minimum = 3
Pop: top = 3, minimum = 3
Pop: top = 5, minimum = 5
*/
