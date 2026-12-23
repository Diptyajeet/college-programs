/*
 * Program : Infix to postfix, then evaluate
 * Idea    : Operators wait in a stack until a weaker operator or ) arrives. Example uses single digits.
 * Time    : O(n)
 */

#include <iostream>
#include <stack>
#include <string>
using namespace std;

int priority(char op)
{
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;                       // for '('
}

string to_postfix(string infix)
{
    stack<char> s;
    string postfix;
    for (char ch : infix)
    {
        if (isdigit(ch))
            postfix += ch;          // numbers go straight to output
        else if (ch == '(')
            s.push(ch);
        else if (ch == ')')
        {
            while (s.top() != '(')
            {
                postfix += s.top();
                s.pop();
            }
            s.pop();                // throw away '('
        }
        else
        {
            // stronger or equal operators must come out first
            while (!s.empty() && priority(s.top()) >= priority(ch))
            {
                postfix += s.top();
                s.pop();
            }
            s.push(ch);
        }
    }
    while (!s.empty())
    {
        postfix += s.top();
        s.pop();
    }
    return postfix;
}

int evaluate(string postfix)
{
    stack<int> s;
    for (char ch : postfix)
    {
        if (isdigit(ch))
        {
            s.push(ch - '0');       // '7' - '0' = 7
            continue;
        }
        int b = s.top(); s.pop();   // second number comes out first
        int a = s.top(); s.pop();
        if (ch == '+') s.push(a + b);
        if (ch == '-') s.push(a - b);
        if (ch == '*') s.push(a * b);
        if (ch == '/') s.push(a / b);
    }
    return s.top();
}

int main()
{
    string infix = "2+3*(7-4)/1";
    string postfix = to_postfix(infix);
    cout << "Infix:   " << infix << endl;
    cout << "Postfix: " << postfix << endl;
    cout << "Value:   " << evaluate(postfix) << endl;
    return 0;
}

/*
OUTPUT
------
Infix:   2+3*(7-4)/1
Postfix: 2374-*1/+
Value:   11
*/
