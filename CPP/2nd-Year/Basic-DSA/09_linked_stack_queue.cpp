/*
 * Program : Stack and queue using linked lists
 * Idea    : Stack: add and remove at the front. Queue: add at the rear, remove from the front.
 * Time    : O(1) each
 */

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *next;
};

// Both classes remove from the front, so they share this parent class
class LinkedBase
{
protected:
    Node *first = nullptr;

public:
    bool empty() { return first == nullptr; }

    int remove()                    // call only when not empty
    {
        Node *node = first;
        int data = node->data;
        first = node->next;
        delete node;
        return data;
    }
};

class Stack : public LinkedBase
{
public:
    void push(int data)
    {
        first = new Node{data, first};      // add at the front
    }
};

class Queue : public LinkedBase
{
    Node *rear = nullptr;

public:
    void enqueue(int data)
    {
        Node *node = new Node{data, nullptr};
        if (empty())
            first = node;
        else
            rear->next = node;              // add at the rear
        rear = node;
    }
};

int main()
{
    Stack s;
    Queue q;
    for (int i = 1; i <= 3; i++)
    {
        s.push(i);
        q.enqueue(i);
    }
    cout << "Added 1, 2, 3 to both" << endl;

    cout << "Stack (last in, first out): ";
    while (!s.empty())
        cout << s.remove() << " ";

    cout << "\nQueue (first in, first out): ";
    while (!q.empty())
        cout << q.remove() << " ";
    cout << endl;
    return 0;
}

/*
OUTPUT
------
Added 1, 2, 3 to both
Stack (last in, first out): 3 2 1
Queue (first in, first out): 1 2 3
*/
