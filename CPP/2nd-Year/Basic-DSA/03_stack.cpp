/*
 * Program : Stack using an array
 * Idea    : LIFO: Last In, First Out. Like a pile of plates.
 * Time    : push, pop, peek O(1)
 */

#include <iostream>
using namespace std;

class Stack
{
    static const int MAX = 3;
    int data[MAX];                  // private: only the class can touch it
    int top;

public:
    Stack() : top(-1) {}            // -1 means the stack is empty

    void push(int value)
    {
        if (top == MAX - 1)
        {
            cout << "Push " << value << ": Stack Overflow" << endl;
            return;
        }
        data[++top] = value;        // move top up, then store
        cout << "Push " << value << endl;
    }

    void pop()
    {
        if (top == -1)
        {
            cout << "Pop: Stack Underflow" << endl;
            return;
        }
        cout << "Pop " << data[top--] << endl;  // read, then move top down
    }

    int peek() { return data[top]; }
};

int main()
{
    Stack s;
    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);                     // no space left
    cout << "Top element = " << s.peek() << endl;
    s.pop();
    s.pop();
    s.pop();
    s.pop();                        // nothing left
    // Ready-made: #include <stack>, then stack<int> s;
    return 0;
}

/*
OUTPUT
------
Push 10
Push 20
Push 30
Push 40: Stack Overflow
Top element = 30
Pop 30
Pop 20
Pop 10
Pop: Stack Underflow
*/
